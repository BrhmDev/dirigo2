#ifndef PRIMITIVE_H
#define PRIMITIVE_H

#include <string>
#include <variant>
#include <vector>

enum class PrimitiveType {
    INT,
    LIST,
    STRING,
    null,
};

struct Primitive {
    Primitive(PrimitiveType type, const std::variant<int, std::string, std::vector<Primitive>>& value);

    PrimitiveType type;
    std::variant<int, std::string, std::vector<Primitive>> value;

    explicit Primitive(const std::string& string);
    explicit Primitive(int integer);
    explicit Primitive(std::vector<Primitive> list);

    Primitive();

    Primitive operator+(const Primitive& rhs) const;

    Primitive operator-(const Primitive& rhs) const;

    Primitive operator&&(const Primitive& rhs) const;

    Primitive operator||(const Primitive& rhs) const;

    Primitive operator*(const Primitive& rhs) const;

    Primitive operator/(const Primitive& rhs) const;

    Primitive operator-() const;

    Primitive operator!() const;

    bool operator==(const Primitive& rhs) const;

    [[nodiscard]] Primitive equals(const Primitive& rhs) const;

    Primitive operator!=(const Primitive& rhs) const;

    Primitive operator<(const Primitive& rhs) const;

    Primitive operator>(const Primitive& rhs) const;

    Primitive operator[](const Primitive& rhs) const;

    [[nodiscard]] int asInt() const;
    [[nodiscard]] const std::string& asString() const;
    [[nodiscard]] const std::vector<Primitive>& asList() const;
};

#endif // PRIMITIVE_H
