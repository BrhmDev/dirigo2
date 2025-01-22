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
    null,
};

struct Primitive {
    PrimitiveType type ;
    std::variant<int, std::string, std::vector<PrimitiveType>> value;

    Primitive(const std::string& string);
    Primitive(int integer);
    Primitive(std::vector<PrimitiveType> list);

    Primitive();

    Primitive(PrimitiveType type, const std::variant<int, std::string, std::vector<PrimitiveType>> &value);

    Primitive operator+(const Primitive& rhs) const;

    Primitive operator-(const Primitive& rhs) const;

    Primitive operator&&(const Primitive& rhs) const;

    Primitive operator||(const Primitive& rhs) const;

    Primitive operator*(const Primitive& rhs) const;

    Primitive operator/(const Primitive& rhs) const;

    Primitive operator-() const;

    Primitive operator!() const;

    Primitive operator==(const Primitive& rhs) const;

    Primitive operator!=(const Primitive& rhs) const;

    Primitive operator<(const Primitive& rhs) const;

    Primitive operator>(const Primitive& rhs) const;

    [[nodiscard]] int asInt() const;
    [[nodiscard]] const std::string& asString() const;
    [[nodiscard]] const std::vector<PrimitiveType>& asList() const;
};

#endif //PRIMITIVE_H
