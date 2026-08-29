#ifndef PROXY_HPP
#define PROXY_HPP

#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace lazy_document {

struct Point { 
    int x; 
    int y; 

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

class Graphic {
public:
    virtual ~Graphic() = default;
    virtual void draw() const = 0;
    virtual Point getExtent() const = 0;
};

class HighResImage final : public Graphic {
public:
    explicit HighResImage(const std::string& filePath)
        : filePath_(filePath) {
        // Simulating heavy, blocking disk I/O
        // In a real application, this reads and decodes large raster data.
        extent_ = {3840, 2160}; // 4K Resolution
    }

    void draw() const override {
        // Simulating the rendering of the pixels to the screen context.
    }

    Point getExtent() const override {
        return extent_;
    }

private:
    std::string filePath_;
    Point extent_;
};

class ImageProxy final : public Graphic {
public:
    // The proxy is initialized instantly with metadata
    ImageProxy(const std::string& filePath, Point extent)
        : filePath_(filePath), extent_(extent) {}

    void draw() const override {
        // Lazy instantiation: only load when forced to draw
        if (!image_) {
            image_ = std::make_unique<HighResImage>(filePath_);
        }
        image_->draw();
    }

    Point getExtent() const override {
        // Return cached extent immediately without loading the real image
        if (image_) {
            return image_->getExtent();
        }
        return extent_;
    }

    // For testing purposes
    bool isInstantiated() const {
        return image_ != nullptr;
    }

private:
    std::string filePath_;
    Point extent_;
    mutable std::unique_ptr<HighResImage> image_;
};

} // namespace lazy_document

#endif // PROXY_HPP
