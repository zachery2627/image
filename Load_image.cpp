#include "iostream"
#include "fstream"
#include "myimage.h"

void load_image(string filename, myImage& image)
{
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return;
    }
    // Process the file
    std::string line;
    std::getline(file, line);
    std::istringstream linestream(line);
    linestream >> image.width >> image.height;

    while (std::getline(file, line)) {
        // Do something with each line
        
        linestream(line);
        
        for(int j=0;j<image.width;j++){
            int value;
            linestream >> value;
            image.data.push_back(value);
        }

    }

    file.close();

}