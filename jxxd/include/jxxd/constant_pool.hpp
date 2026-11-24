#pragma once

#include <cstdint>

#include "jxxu/bytecode.hpp"

namespace jxxd {

struct Constant {
    const std::uint8_t type;

    Constant(std::int32_t v)
        : type{ jxxu::ConstantType::INT }
        , intValue{ v } {
    }

    union {
        const std::int32_t intValue;
    };
};

} // namespace jxxd
