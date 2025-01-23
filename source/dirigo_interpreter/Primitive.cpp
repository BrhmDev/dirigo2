#include "Primitive.h"
#include <stdexcept>

int Primitive::asInt() const {
    if (type != PrimitiveType::INT) {
        throw std::runtime_error("Type error: Expected INT");
    }
    return std::get<int>(value);
}

const std::string &Primitive::asString() const {
    if (type != PrimitiveType::STRING) {
        throw std::runtime_error("Type error: Expected STRING");
    }
    return std::get<std::string>(value);
}

std::vector<Primitive> & Primitive::asList() const {
    if (type != PrimitiveType::LIST) {
        throw std::runtime_error("Type error: Expected LIST");
    }
    return (std::vector<Primitive>&) std::get<std::vector<Primitive>>(value);
}

Primitive Primitive::operator+(const Primitive &rhs) const {
    if (type != rhs.type) {
        throw std::runtime_error("Cannot sum incompatible types!");
    }
    if (type == PrimitiveType::STRING) return Primitive(this->asString() + rhs.asString());
    return Primitive(this->asInt() + rhs.asInt());
}

Primitive::Primitive() : type(PrimitiveType::null) {}

Primitive::Primitive(const std::string &string) : type(PrimitiveType::STRING), value(string) {}

Primitive::Primitive(std::vector<Primitive> list) : type(PrimitiveType::LIST), value(list) {}

Primitive::Primitive(int integer) : type(PrimitiveType::INT), value(integer) {}

Primitive Primitive::operator-(const Primitive &rhs) const {
    return Primitive(this->asInt() - rhs.asInt());
}

Primitive Primitive::operator&&(const Primitive &rhs) const {
    return Primitive(this->asInt() && rhs.asInt());
}

Primitive Primitive::operator||(const Primitive &rhs) const {
    return Primitive(this->asInt() || rhs.asInt());
}

Primitive Primitive::operator*(const Primitive &rhs) const {
    return Primitive(this->asInt() * rhs.asInt());
}

Primitive Primitive::operator/(const Primitive &rhs) const {
    if (rhs.asInt() == 0) {
        throw std::runtime_error("Cannot divide by 0!");
    }
    return Primitive(this->asInt() / rhs.asInt());
}

Primitive Primitive::operator-() const {
    return Primitive(-this->asInt());
}

Primitive::Primitive(PrimitiveType type, const std::variant<int, std::string, std::vector<Primitive>> &value)
        : type(type), value(value) {}

Primitive Primitive::operator!() const {
    return Primitive(!this->asInt());
}

bool Primitive::operator==(const Primitive &rhs) const {
    return this->type == rhs.type && this->value == rhs.value;
}

Primitive Primitive::equals(const Primitive &rhs) const {
    return Primitive(this->type == rhs.type && this->value == rhs.value);
}

Primitive Primitive::operator!=(const Primitive &rhs) const {
    return !(this->equals(rhs));
}

Primitive Primitive::operator<(const Primitive &rhs) const {
    return Primitive(this->asInt() < rhs.asInt());
}

Primitive Primitive::operator>(const Primitive &rhs) const {
    return Primitive(this->asInt() > rhs.asInt());
}

Primitive Primitive::operator[](const Primitive &rhs) const {
    int idx = rhs.asInt();
    if (idx < 0) {
        throw std::runtime_error("");
    }
    if (type == PrimitiveType::LIST) {
        auto list = this->asList();
        if (idx >= list.size()) {
            throw std::runtime_error("Index out of bound exception.");
        }
        return list[idx];
    } else if (type == PrimitiveType::STRING) {
        auto string = this->asString();
        if (idx >= string.size()) {
            throw std::runtime_error("Index out of bound exception.");
        }
        return Primitive(std::string(1, string[idx]));
    }
    throw std::runtime_error("Can only subscript lists or strings.");
}
