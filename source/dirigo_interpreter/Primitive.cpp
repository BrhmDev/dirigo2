#include "Primitive.h"

int Primitive::asInt() const {
    if (type != PrimitiveType::INT) {
        throw std::runtime_error("Type error: Expected INT");
    }
    return std::get<int>(value);
}

bool Primitive::asBool() const {
    if (type != PrimitiveType::BOOL) {
        throw std::runtime_error("Type error: Expected BOOL");
    }
    return std::get<bool>(value);
}

const std::string &Primitive::asString() const {
    if (type != PrimitiveType::STRING) {
        throw std::runtime_error("Type error: Expected STRING");
    }
    return std::get<std::string>(value);
}

const std::vector<PrimitiveType> &Primitive::asList() const {
    if (type != PrimitiveType::LIST) {
        throw std::runtime_error("Type error: Expected LIST");
    }
    return std::get<std::vector<PrimitiveType>>(value);
}
