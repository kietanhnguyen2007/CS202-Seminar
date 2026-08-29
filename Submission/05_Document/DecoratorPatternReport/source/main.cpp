#include "decorator.hpp"

#include <iostream>

int main() {
    const notification::Recipient recipient{
        "student@hcmus.edu.vn",
        "+84901234567",
        "device-group-55"
    };
    const notification::Message message{
        "Enrollment update",
        "The registration request has been approved. Open the portal for details."
    };
    const notification::NotificationPreferences preferences{true, true, true};
    const auto notifier = notification::buildNotifier(preferences);
    const notification::DeliveryLog deliveries = notifier->send(recipient, message);

    for (const auto& delivery : deliveries) {
        std::cout << delivery.channel << " -> " << delivery.destination
                  << " | " << delivery.payload << '\n';
    }
}
