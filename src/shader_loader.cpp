#include "shader_loader.h" 
#include <fstream>
#include <iostream> 

/* Load a shader and read it */
std::string loadShader(const std::string& path) {
    std::ifstream in(path); 
    if (!in.is_open()) {
        std::cerr << "Error opening shader: " << path << "\n";
        return "";
    }
    return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}