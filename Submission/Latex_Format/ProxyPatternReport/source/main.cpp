#include "proxy.hpp"

#include <iostream>
#include <vector>

using namespace lazy_document;

int main() {
    std::cout << "--- Opening Document ---\n";
    // Document loads proxies, not the heavy images directly
    std::vector<std::unique_ptr<Graphic>> document;
    document.push_back(std::make_unique<ImageProxy>("page1_photo.png", Point{3840, 2160}));
    document.push_back(std::make_unique<ImageProxy>("page2_photo.png", Point{3840, 2160}));
    document.push_back(std::make_unique<ImageProxy>("page3_photo.png", Point{3840, 2160}));

    std::cout << "--- Layout Phase ---\n";
    for (const auto& graphic : document) {
        Point size = graphic->getExtent(); // Instantaneous
        std::cout << "Allocated layout space: " << size.x << "x" << size.y << "\n";
    }

    std::cout << "--- Rendering Phase (User scrolls to Page 1) ---\n";
    // Only the first image is actually drawn, saving RAM and CPU for the rest.
    std::cout << "Drawing first image...\n";
    document[0]->draw(); 

    std::cout << "Done.\n";
    return 0;
}
