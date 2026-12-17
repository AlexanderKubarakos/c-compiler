#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <stdexcept>

static const std::string test_data_path = "../../test/test_data/";

static std::string readFile(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file: " + filePath);
    }

    std::ostringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

static std::string readTestData(const std::string& filePath) {
    return readFile(test_data_path + filePath);
}