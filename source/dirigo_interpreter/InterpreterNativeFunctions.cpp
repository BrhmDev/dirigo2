#include "Interpreter.h"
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
                print(*it, Primitive(PrimitiveType::INT, 0));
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
    return {PrimitiveType::LIST, result};
}

void Interpreter::NativeFunctions::move(const Primitive& oldAddress, const Primitive& newAddress) {
    if (!std::filesystem::exists(oldAddress.asString())) {
        throw std::invalid_argument("Location does not exist.");
    }
    if (!std::filesystem::exists(newAddress.asString())) {
        throw std::invalid_argument("Destination does not exist.");
    }
    rename(oldAddress.asString().c_str(), (newAddress.asString()+"/"+oldAddress.asString()).c_str());
}
