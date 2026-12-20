/*
    Format.hpp

    Contains type Format to store individual Formats and secondary 
    extension name and contains a a list of video, audio, and image
    Formats that ffmpeg supports.
*/

#ifndef FormatS_HPP
#define FormatS_HPP

#include <array>
#include <string>

class Format {
public:
    static const int VIDEO = 0;
    static const int AUDIO = 1;
    static const int IMAGE = 2;
    static const int UNKNOWN = 3;

    // default constructor
    Format();

    // manual constructor
    Format(const std::string& main, const std::string& other, const int type);
    
    // filename to format constructor
    Format(const std::string& filename);

    int getType() const { return type; }
    std::string getExtension() const { return mainExtension; }

    bool operator==(const std::string& rhs);

private:
    std::string mainExtension;
    std::string otherExtension;
    int type;
    static const std::array<Format, 29> Formats;
};

#endif
