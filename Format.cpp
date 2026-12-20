#include "Format.hpp"

const std::array<Format, 29> Format::Formats = {{
    // video Formats
    {"mp4",  "",      Format::VIDEO},
    {"m4v",  "",      Format::VIDEO},
    {"mkv",  "",      Format::VIDEO},
    {"webm", "",      Format::VIDEO},
    {"mov",  "",      Format::VIDEO},
    {"avi",  "",      Format::VIDEO},
    {"flv",  "",      Format::VIDEO},
    {"f4v",  "",      Format::VIDEO},
    {"wmv",  "asf",   Format::VIDEO},

    // audio Formats
    // lossy
    {"mp3",  "",      Format::AUDIO},
    {"aac",  "",      Format::AUDIO},
    {"m4a",  "",      Format::AUDIO},
    {"ogg",  "oga",   Format::AUDIO},
    {"opus", "",      Format::AUDIO},
    {"wma",  "",      Format::AUDIO},
    // lossless
    {"flac", "",      Format::AUDIO},
    {"wav",  "",      Format::AUDIO},
    {"aif",  "aiff",  Format::AUDIO},
    {"thd",  "truehd", Format::AUDIO},

    // image Formats
    {"jpg",  "jpeg",  Format::IMAGE},
    {"png",  "",      Format::IMAGE},
    {"gif",  "",      Format::IMAGE},
    {"bmp",  "",      Format::IMAGE},
    {"tif",  "tiff",  Format::IMAGE},
    {"webp", "",      Format::IMAGE},
    {"avif", "",      Format::IMAGE},
    {"heif", "heic",  Format::IMAGE},
    {"ico",  "",      Format::IMAGE},
    {"svg",  "",      Format::IMAGE}
}};

// default constructor
Format::Format() 
    : mainExtension(""), otherExtension(""), type(UNKNOWN) {}

// manual constructor
Format::Format(const std::string& main, const std::string& other, const int type  = 3) 
    : mainExtension(main), otherExtension(other), type(type) {}

// filename to format constructor
Format::Format(const std::string& filename) {
    
    // search for extension
    std::string extension;
    {
        int traversed = 0;
        for (int i = filename.size() - 1; i > -1; --i) {
            // replace extension
            if (filename[i] == '.') {
                extension = filename.substr(i + 1, traversed);
            }
            ++traversed;
        }
    }
    
    for (int i = 0; i < Formats.size(); ++i) {
        if (extension == Formats[i].mainExtension || extension == Formats[i].otherExtension)
        {
            mainExtension = Formats[i].mainExtension;
            otherExtension = Formats[i].otherExtension;
            type = Formats[i].type;

            return;
        }
    }
    
    mainExtension = extension;
    otherExtension = "";
    type = UNKNOWN;
}

bool Format::operator==(const std::string& rhs) {
    if (mainExtension == rhs)
        return true;
    if (otherExtension == rhs)
        return true;
    
    return false;
}
