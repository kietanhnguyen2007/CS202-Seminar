#include "proxy.hpp"

#include <iostream>
#include <stdexcept>
#include <string>
#include <functional>

namespace {

void expect(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void testProxyInitialization() {
    lazy_document::ImageProxy proxy("test.png", {100, 200});
    
    expect(!proxy.isInstantiated(), "Proxy should not instantiate RealSubject on creation");
    
    auto extent = proxy.getExtent();
    expect(extent.x == 100 && extent.y == 200, "Proxy must return cached extent without loading");
    expect(!proxy.isInstantiated(), "getExtent() must not trigger instantiation");
}

void testDeferredLoading() {
    lazy_document::ImageProxy proxy("test.png", {1920, 1080});
    expect(!proxy.isInstantiated(), "RealSubject should not be instantiated yet");
    
    proxy.draw();
    expect(proxy.isInstantiated(), "RealSubject must be instantiated after draw() is called");
}

void testSubstitutability() {
    auto img = std::make_unique<lazy_document::HighResImage>("real.png");
    auto proxy = std::make_unique<lazy_document::ImageProxy>("proxy.png", lazy_document::Point{800, 600});
    
    lazy_document::Graphic* g1 = img.get();
    lazy_document::Graphic* g2 = proxy.get();
    
    expect(g1->getExtent().x == 3840, "RealSubject should return its hardcoded size");
    expect(g2->getExtent().x == 800, "Proxy should return cached size");
    
    g2->draw(); // Trigger instantiation
    expect(g2->getExtent().x == 3840, "Proxy should return real size after instantiation");
}

} // namespace

int main() {
    const std::pair<const char*, std::function<void()>> tests[] = {
        {"proxy initialization", testProxyInitialization},
        {"deferred loading", testDeferredLoading},
        {"substitutability", testSubstitutability}
    };

    for (const auto& [name, test] : tests) {
        test();
        std::cout << "PASS: " << name << '\n';
    }
}
