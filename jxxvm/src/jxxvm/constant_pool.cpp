#include "jxxvm/constant_pool.hpp"

#include "jxxu/bytecode.hpp"
#include "jxxu/bytes_to_x.hpp"

#include <array>
#include <format>
#include <stdexcept>

namespace jxxvm {

namespace {

template<typename T>
T getValue(std::ifstream& file) {
    std::array<std::uint8_t, sizeof(T)> bytes;
    file.read(reinterpret_cast<char*>(bytes.data()), bytes.size());
    return jxxu::bytesTo<T>(bytes);
}

} // namespace

ConstantPool::ConstantPool(std::ifstream& file) {
    const std::uint32_t size = getValue<std::uint32_t>(file);

    constants.reserve(size);

    for (std::uint32_t i = 0; i < size; i++) {
        switch (file.get()) {
            case jxxu::ConstantType::NO_CONSTANT:
                constants.emplace_back(Constant{ .type = jxxu::ConstantType::NO_CONSTANT });
                break;
            case jxxu::ConstantType::INT:
                constants.emplace_back(Constant{ .type = jxxu::ConstantType::INT, .intValue = getValue<std::int32_t>(file) });
                break;
        }
    }
}

auto ConstantPool::get(std::uint16_t index) const -> const Constant& {
    if (index >= constants.size()) {
        throw std::runtime_error(std::format("error: invalid constant index ({})", index));
    }

    return constants[index];
}

} // namespace jxxvm
