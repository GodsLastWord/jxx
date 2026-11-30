#pragma once

#include <fstream>
#include <vector>

namespace jxxvm {

class ConstantPool {
    struct Constant {
        std::uint8_t type;

        union {
            std::int32_t intValue;
        };
    };

    std::vector<Constant> constants;

public:
    explicit ConstantPool(std::ifstream&);

    auto get(std::uint16_t) const -> const Constant&;
};

} // namespace jxxvm
