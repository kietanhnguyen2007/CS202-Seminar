#include "decorator.hpp"

#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

void expect(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void testEmailOnly() {
    notification::EmailNotifier notifier;
    const auto result = notifier.send(
        {"a@hcmus.edu.vn", "+841", "device-a"},
        {"Subject", "Body"}
    );
    expect(result.size() == 1, "Email-only configuration must create one delivery");
    expect(result[0].channel == "EMAIL", "The base component must send email");
}

void testRuntimeComposition() {
    const auto notifier = notification::buildNotifier({true, true, true});
    const auto result = notifier->send(
        {"a@hcmus.edu.vn", "+841", "device-a"},
        {"Subject", "Body"}
    );
    expect(result.size() == 4, "Three decorators must add three responsibilities");
    expect(result[0].channel == "EMAIL", "Email must remain the base delivery");
    expect(result[1].channel == "SMS", "SMS must be the first decoration");
    expect(result[2].channel == "PUSH", "Push must be the second decoration");
    expect(result[3].channel == "AUDIT", "Audit must be the outer decoration");
}

void testMissingOptionalDestination() {
    const auto notifier = notification::buildNotifier({true, true, false});
    const auto result = notifier->send(
        {"a@hcmus.edu.vn", "", ""},
        {"Subject", "Body"}
    );
    expect(result.size() == 1, "Missing optional destinations must be skipped");
}

void testSmsLengthLimit() {
    std::unique_ptr<notification::Notifier> notifier =
        std::make_unique<notification::EmailNotifier>();
    notifier = std::make_unique<notification::SmsDecorator>(std::move(notifier));
    const auto result = notifier->send(
        {"a@hcmus.edu.vn", "+841", ""},
        {"Subject", std::string(100, 'x')}
    );
    expect(result[1].payload.size() == 80, "SMS payload must be shortened to 80 characters");
    expect(result[1].payload.substr(77) == "...", "Shortened SMS payload must end with ellipsis");
}

void testNullComponentRejected() {
    bool rejected = false;
    try {
        notification::SmsDecorator invalid(nullptr);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    expect(rejected, "A decorator must reject a null component");
}

void testStableAuditDigest() {
    const auto first = notification::buildNotifier({false, false, true});
    const auto second = notification::buildNotifier({false, false, true});
    const notification::Recipient recipient{"a@hcmus.edu.vn", "+841", "device-a"};
    const notification::Message message{"Subject", "Body"};
    const auto firstResult = first->send(recipient, message);
    const auto secondResult = second->send(recipient, message);
    expect(firstResult.back().payload == secondResult.back().payload,
           "Equal inputs must produce an equal audit digest");
}

}

int main() {
    const std::pair<const char*, std::function<void()>> tests[] = {
        {"email only", testEmailOnly},
        {"runtime composition", testRuntimeComposition},
        {"missing optional destination", testMissingOptionalDestination},
        {"SMS length limit", testSmsLengthLimit},
        {"null component", testNullComponentRejected},
        {"stable audit digest", testStableAuditDigest}
    };

    for (const auto& [name, test] : tests) {
        test();
        std::cout << "PASS: " << name << '\n';
    }
}
