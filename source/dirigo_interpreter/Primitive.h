#ifndef PRIMITIVE_H
#define PRIMITIVE_H

#include <stdexcept>
#include <string>
#include <variant>
#include <vector>

enum class PrimitiveType {
    INT,
    STRING,
    LIST,
};

struct Primitive {
    PrimitiveType type ;
    std::variant<int, std::string, std::vector<PrimitiveType>> value;

    [[nodiscard]] int asInt() const;
    [[nodiscard]] const std::string& asString() const;
    [[nodiscard]] const std::vector<PrimitiveType>& asList() const;
};

#endif //PRIMITIVE_H
