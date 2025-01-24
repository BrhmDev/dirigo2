#include "Interpreter.h"
#include "../FileReader.h"
#include <iostream>
#include <filesystem>

void Interpreter::NativeFunctions::print(const Primitive& value, const Primitive& newLine) {
    switch (value.type) {
        case PrimitiveType::INT:
            std::cout << value.asInt();
            break;
        case PrimitiveType::STRING:
            std::cout << value.asString();
            break;
        case PrimitiveType::LIST: {
            std::cout << "[";
            auto& list = value.asList();
            for (auto it = list.begin(); it < list.end(); ++it) {
                print(*it, Primitive(false));
                if (it + 1 != list.end()) {
                    std::cout << ", ";
                }
            }
            std::cout << "]";
            break;
        }
        case PrimitiveType::null:
            break;
    }
    if (newLine.asInt()) {
        std::cout << std::endl;
    }
}

Primitive Interpreter::NativeFunctions::dir(const Primitive& value) {
    if (value.type != PrimitiveType::STRING) {
        throw std::invalid_argument("Invalid argument type for dir.");
    }
    if (!std::filesystem::exists(value.asString())) {
        throw std::invalid_argument("Directory does not exist.");
    }
    std::vector<Primitive> result = {};
    for (const auto &entry : std::filesystem::directory_iterator(value.asString())) {
        result.emplace_back(PrimitiveType::STRING, entry.path().string());
    }
    return Primitive {result};
}

void Interpreter::NativeFunctions::move(const Primitive& oldAddress, const Primitive& newAddress) {
    if (oldAddress.type != PrimitiveType::STRING || newAddress.type != PrimitiveType::STRING) {
        throw std::invalid_argument("Invalid argument type for move().");
    }
    if (!std::filesystem::exists(oldAddress.asString())) {
        throw std::invalid_argument("Location does not exist.");
    }
    if (!std::filesystem::exists(newAddress.asString())) {
        std::filesystem::create_directory(newAddress.asString());
    }
    std::string fileName = "";
    for (int i = oldAddress.asString().size()-1; i >= 0; --i) {
        if (oldAddress.asString()[i] != '/') {
            fileName = oldAddress.asString()[i] + fileName;
        } else {
            break;
        }
    }
    rename(oldAddress.asString().c_str(), (newAddress.asString() + "/" + fileName).c_str());
}

void Interpreter::NativeFunctions::copy(const Primitive& oldAddress, const Primitive& newAddress) {
    if (oldAddress.type != PrimitiveType::STRING || newAddress.type != PrimitiveType::STRING) {
        throw std::invalid_argument("Invalid argument type for move().");
    }
    if (!std::filesystem::exists(oldAddress.asString())) {
        throw std::invalid_argument("Location does not exist.");
    }
    if (!std::filesystem::exists(newAddress.asString())) {
        std::filesystem::create_directory(newAddress.asString());
    }
    std::string fileName;
    for (int i = oldAddress.asString().size()-1; i >= 0; --i) {
        if (oldAddress.asString()[i] != '/') {
            fileName = oldAddress.asString()[i] + fileName;
        } else {
            break;
        }
    }
    std::filesystem::copy(oldAddress.asString().c_str(), (newAddress.asString() + "/" + fileName).c_str());
}

void Interpreter::NativeFunctions::remove(const Primitive& file) {
    if (file.type != PrimitiveType::STRING) {
        throw std::invalid_argument("Invalid argument type for remove().");
    }
    if (!std::filesystem::exists(file.asString())) {
        throw std::invalid_argument("Location does not exist.");
    }
    std::filesystem::remove_all(file.asString());
}

Primitive Interpreter::NativeFunctions::enumerate(const Primitive& begin, const Primitive& end) {
    if (begin.type != PrimitiveType::INT || end.type != PrimitiveType::INT) {
        throw std::invalid_argument("Invalid argument type for enumerate().");
    }
    std::vector<Primitive> result = {};
    for (int i = begin.asInt(); i < end.asInt(); i++) {
        result.emplace_back(PrimitiveType::INT, i);
    }
    return {PrimitiveType::LIST, result};
}

Primitive Interpreter::NativeFunctions::length(const Primitive& primitive) {
    if (primitive.type == PrimitiveType::STRING) {
        return Primitive {static_cast<int>(primitive.asString().size())};
    }
    if (primitive.type == PrimitiveType::LIST) {
        return Primitive {static_cast<int>(primitive.asList().size())};
    }
    throw std::invalid_argument("Invalid argument type for length().");
}

Primitive Interpreter::NativeFunctions::listAdd(Primitive& list, const Primitive& element) {
    if (list.type != PrimitiveType::LIST) {
        throw std::invalid_argument("Invalid argument type for list in listAdd().");
    }
    auto result = std::get<std::vector<Primitive>>(list.value);
    result.push_back(element);
    list.value = std::move(result);
    return list;
}

Primitive Interpreter::NativeFunctions::readFile(Primitive& file) {
    FileReader f(file.asString());
    if (!f.readFile()) {
        throw std::runtime_error("File with name: " + file.asString() + ", could not be read in readFile().");
    }
    return Primitive(f.getContent());
}

Primitive Interpreter::NativeFunctions::stringToInt(Primitive& str) {
    const std::string& value = str.asString();
    try {
        return Primitive(std::stoi(value));
    } catch (std::exception& e) {
        throw std::runtime_error("Failed to convert string to int in stringToInt().");
    }
}
