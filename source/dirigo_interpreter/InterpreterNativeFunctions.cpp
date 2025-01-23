#include <iostream>
#include "Interpreter.h"

void Interpreter::NativeFunctions::print(const Primitive &value) {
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
            for (auto it = list.begin(); it < list.end(); it++) {
                print(*it);
                if ((it + 1) != list.end()) {
                    std::cout << ", ";
                }
            }
            std::cout << "]";
            break;
        }
        case PrimitiveType::null:
            break;
    }
}
