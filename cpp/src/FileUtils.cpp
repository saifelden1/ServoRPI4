#include "../inc/FileUtils.hpp"
#include <fstream>
#include <iostream>
#include <stdexcept>

// Overwrite file content
void writeFile(const std::string &path, const std::string &value) {
    std::ofstream fs(path);
    if (!fs.is_open()) {
        throw std::runtime_error("Cannot open " + path + " for writing. Check permissions or if the file exists.");
    }
    fs << value;
    fs.close();
}

// Read file content
std::string readFile(const std::string &path) {
    std::ifstream fs(path);
    if (!fs.is_open()) {
        throw std::runtime_error("Cannot open " + path + " for reading. Check permissions or if the file exists.");
    }
    std::string content;
    std::getline(fs, content);   // read one line
    fs.close();
    return content;
}

// Append to file
void appendFile(const std::string &path, const std::string &value, bool newline) {
    std::ofstream fs(path, std::ios::app);
    if (!fs.is_open()) {
        throw std::runtime_error("Cannot open " + path + " for appending. Check permissions or if the file exists.");
    }
    if (newline) {
        fs << "\n" << value;
    } else {
        fs << value;
    }
    fs.close();
}
