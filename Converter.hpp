/*
    Converter.hpp

    Contains methods to convert files into
    different formats using ffmpeg
*/

#ifndef CONVERTER_HPP
#define CONVERTER_HPP

#include <string>
#include "File.hpp"
#include "Format.hpp"

namespace Converter {
    
    // Checks if ffmpeg is installed
    bool isInstalled();

    // converts a file given proper file path to outputFormat
    bool convertFile(const File& input, const Format& outputFormat);
    
    // changes filename extensions to the newFormat
    std::string changeExtension(std::string fileName, const Format& newFormat);
}

#endif
