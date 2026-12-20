#include "Converter.hpp"

#define DEBUG

#ifdef DEBUG
    #include <iostream>
#endif

// changes the end of extension
std::string Converter::changeExtension(std::string fileName, const Format& newFormat) {

    // searchs for old extension
    int traversed = 0;
    for (int i = fileName.size() - 1; i > -1; --i) {
        ++traversed;

        // replace extension
        if (fileName[i] == '.') {
            // special case for no extension
            if (traversed != 0)
                fileName.erase(i, traversed);
            fileName += '.' + newFormat.getExtension();

            return fileName;
        }
    }

    // no '.' found in file name
    return fileName += '.' + newFormat.getExtension();
}

bool Converter::convert(const File& input, const Format& outputFormat) {

    
    std::string outputName = changeExtension(input.name, outputFormat);
    #ifdef DEBUG
        std::cout << outputName << '\n';
    #endif
    std::string shellCommand = 
        "cd " + input.path + "; ffmpeg -y -i " + input.name + ' ' + outputName;
    #ifdef DEBUG
        std::cout << shellCommand << '\n';
    #endif
    std::system(shellCommand.c_str());

    return true;
}
