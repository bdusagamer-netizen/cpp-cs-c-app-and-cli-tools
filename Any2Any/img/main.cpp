#include "Any2Any(img).hpp"
#include <iostream>
#include <algorithm>

// Define implementations for the header-only libs
#define STB_IMAGE_IMPLEMENTATION
#include "deps/stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "deps/stb_image_write.h"

std::string ImageConverter::get_extension(const std::string& filename) {
    size_t dotPos = filename.find_last_of(".");
    if (dotPos == std::string::npos) return "";
    std::string ext = filename.substr(dotPos + 1);
    std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
    return ext;
}

bool ImageConverter::process(const std::string& input, const std::string& output) {
    int width, height, channels;
    // Load image into raw pixel buffer (unsigned char*)
    unsigned char* data = stbi_load(input.c_str(), &width, &height, &channels, 0);
    
    if (!data) {
        std::cerr << "Failed to load: " << input << " (" << stbi_failure_reason() << ")" << std::endl;
        return false;
    }

    std::string ext = get_extension(output);
    int success = 0;

    // Save based on target extension
    if (ext == "png") {
        success = stbi_write_png(output.c_str(), width, height, channels, data, width * channels);
    } else if (ext == "jpg" || ext == "jpeg") {
        success = stbi_write_jpg(output.c_str(), width, height, channels, data, 90); // 90 is quality
    } else if (ext == "bmp") {
        success = stbi_write_bmp(output.c_str(), width, height, channels, data);
    } else if (ext == "tga") {
        success = stbi_write_tga(output.c_str(), width, height, channels, data);
    } else {
        std::cerr << "Unsupported output format: " << ext << std::endl;
    }

    stbi_image_free(data); // Free the buffer
    return success != 0;
}

int main(int argc, char** argv) {
    if (argc < 3) {
        std::cout << "Usage: imgconv <input> <output>\nFormats: jpg, png, bmp, tga" << std::endl;
        return 1;
    }

    ImageConverter conv;
    if (conv.process(argv[1], argv[2])) {
        std::cout << "Successfully converted " << argv[1] << " to " << argv[2] << std::endl;
    } else {
        return 1;
    }
    return 0;
}
