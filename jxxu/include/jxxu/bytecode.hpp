#pragma once

#include <fstream>
#include <cstddef>
#include <cstdint>

#include "bytes_to_x.hpp"

namespace jxxu {

struct BytecodeInstruction {
    enum : std::uint8_t {
        NO_INSTRUCTION,

        LOAD_CONSTANT,

        JUMP,
        JUMP_IF_FALSE,

        INT_ADD,
        INT_SUB,
        INT_MUL,
        INT_DIV,
        INT_MOD,
        INT_NEG,
        INT_LT,
        INT_GT,
        INT_EQ,
        INT_NOT,
        INT_AND,
        INT_OR,
        INT_STORE,
        INT_LOAD,
    };
};

struct ConstantType {
    enum : std::uint8_t {
        NO_CONSTANT,

        INT,
    };
};

bool containsJXXBytecode(std::ifstream&);

template<typename T>
T getValue(std::ifstream& file) {
    std::array<std::uint8_t, sizeof(T)> bytes;
    file.read(reinterpret_cast<char*>(bytes.data()), bytes.size());
    return jxxu::bytesTo<T>(bytes);
}


} // namespace jxxu

namespace jxxu::info {

constexpr std::uint32_t MAGIC_NUMBER{ 0xDEAD'C0DE };

constexpr std::uint16_t MAJOR_VERSION{ 0 };
constexpr std::uint16_t MINOR_VERSION{ 0 };

constexpr std::size_t HEADER_SIZE{
    sizeof(MAGIC_NUMBER)  +
    sizeof(MAJOR_VERSION) +
    sizeof(MINOR_VERSION)
};

} // namespace jxxu::info
