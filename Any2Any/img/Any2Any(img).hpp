#ifndef CONVERTER_HPP
#define CONVERTER_HPP

#include <string>
#include <vector>

class ImageConverter {
public:
    // Load, convert, and save the image
    bool process(const std::string& input, const std::string& output);

private:
    std::string get_extension(const std::string& filename);
};

#endif
