#ifndef FILE_HPP
#define FILE_HPP

#include <string>
#include <filesystem>
#include "Format.hpp"

struct File {
    std::string path;
    std::string name;
    Format format;

    File(const std::string& filePath) {
        std::filesystem::path file = filePath;
        path = file.parent_path();
        name = file.filename();
        format = Format(filePath);
    }

    File()
    : path(""), name (""), format(Format()) {}
};

#endif
