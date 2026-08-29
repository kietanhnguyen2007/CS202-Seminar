#pragma once

#include <cstdint>
#include <iomanip>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace notification {

struct Recipient {
    std::string email;
    std::string phone;
    std::string deviceToken;
};

struct Message {
    std::string subject;
    std::string body;
};

struct Delivery {
    std::string channel;
    std::string destination;
    std::string payload;
};

using DeliveryLog = std::vector<Delivery>;

class Notifier {
public:
    virtual ~Notifier() = default;
    virtual DeliveryLog send(const Recipient& recipient, const Message& message) const = 0;
};

class EmailNotifier final : public Notifier {
public:
    DeliveryLog send(const Recipient& recipient, const Message& message) const override {
        if (recipient.email.empty()) {
            throw std::invalid_argument("An email address is required");
        }
        return {{"EMAIL", recipient.email, message.subject + ": " + message.body}};
    }
};

class NotifierDecorator : public Notifier {
public:
    explicit NotifierDecorator(std::unique_ptr<Notifier> wrapped)
        : wrapped_(std::move(wrapped)) {
        if (!wrapped_) {
            throw std::invalid_argument("A decorator requires a wrapped notifier");
        }
    }

protected:
    DeliveryLog forward(const Recipient& recipient, const Message& message) const {
        return wrapped_->send(recipient, message);
    }

private:
    std::unique_ptr<Notifier> wrapped_;
};

class SmsDecorator final : public NotifierDecorator {
public:
    using NotifierDecorator::NotifierDecorator;

    DeliveryLog send(const Recipient& recipient, const Message& message) const override {
        DeliveryLog log = forward(recipient, message);
        if (!recipient.phone.empty()) {
            log.push_back({"SMS", recipient.phone, shorten(message.body, 80)});
        }
        return log;
    }

private:
    static std::string shorten(const std::string& text, std::size_t limit) {
        if (text.size() <= limit) {
            return text;
        }
        return text.substr(0, limit - 3) + "...";
    }
};

class PushDecorator final : public NotifierDecorator {
public:
    using NotifierDecorator::NotifierDecorator;

    DeliveryLog send(const Recipient& recipient, const Message& message) const override {
        DeliveryLog log = forward(recipient, message);
        if (!recipient.deviceToken.empty()) {
            log.push_back({"PUSH", recipient.deviceToken, message.subject});
        }
        return log;
    }
};

class AuditDecorator final : public NotifierDecorator {
public:
    using NotifierDecorator::NotifierDecorator;

    DeliveryLog send(const Recipient& recipient, const Message& message) const override {
        DeliveryLog log = forward(recipient, message);
        const std::string material = recipient.email + recipient.phone +
                                     recipient.deviceToken + message.subject + message.body;
        log.push_back({"AUDIT", "notification-ledger", digest(material)});
        return log;
    }

private:
    static std::string digest(const std::string& value) {
        std::uint64_t hash = 14695981039346656037ull;
        for (unsigned char byte : value) {
            hash ^= byte;
            hash *= 1099511628211ull;
        }
        std::ostringstream output;
        output << std::hex << std::setw(16) << std::setfill('0') << hash;
        return output.str();
    }
};

struct NotificationPreferences {
    bool sms = false;
    bool push = false;
    bool audit = false;
};

inline std::unique_ptr<Notifier> buildNotifier(const NotificationPreferences& preferences) {
    std::unique_ptr<Notifier> notifier = std::make_unique<EmailNotifier>();
    if (preferences.sms) {
        notifier = std::make_unique<SmsDecorator>(std::move(notifier));
    }
    if (preferences.push) {
        notifier = std::make_unique<PushDecorator>(std::move(notifier));
    }
    if (preferences.audit) {
        notifier = std::make_unique<AuditDecorator>(std::move(notifier));
    }
    return notifier;
}

}
