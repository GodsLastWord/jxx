#include "jxxu/bytecode.hpp"

namespace jxxu {

bool containsJXXBytecode(std::ifstream& file) {
    file.seekg(0, std::ios::beg);

    using TypeOfMagicNumber = std::remove_const_t<decltype(jxxu::info::MAGIC_NUMBER)>;

    std::uint32_t magicNumber = getValue<TypeOfMagicNumber>(file);

    if (magicNumber != jxxu::info::MAGIC_NUMBER) {
        return false;
    }

    // TODO: check versions

    return true;
}


}
