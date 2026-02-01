#ifndef FILE_UTILS_HPP
#define FILE_UTILS_HPP

#include <string>

// Write (overwrite) content into a file
void writeFile(const std::string &path, const std::string &value);

// Read content from a file (returns first token or line)
std::string readFile(const std::string &path);

// Append content to a file (adds at the end, optionally with newline)
void appendFile(const std::string &path, const std::string &value, bool newline = true);

#endif // FILE_UTILS_HPP
