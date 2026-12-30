#include <array>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <print>
#include <vector>

#include "jxxu/bytes_to_x.hpp"
#include "jxxvm/constant_pool.hpp"
#include "jxxvm/virtual_machine.hpp"

#include "jxxu/bytecode.hpp"

std::vector<std::uint8_t> parseBytecode(std::ifstream& file) {
    std::uint32_t size;
    {
        std::array<std::uint8_t, sizeof(std::uint32_t)> bytes;
        file.read(reinterpret_cast<char*>(bytes.data()), bytes.size());
        size = jxxu::bytesTo<std::uint32_t>(bytes);
    }

    std::vector<std::uint8_t> bytecode;
    bytecode.resize(size);

    file.read(reinterpret_cast<char*>(bytecode.data()), size);

    return bytecode;
}

std::uint16_t parseIntVariableCount(std::ifstream& file) {
    std::uint8_t b1 = file.get();
    std::uint8_t b2 = file.get();

    return jxxu::bytesTo<std::uint16_t>({ b1, b2 });
}

int main(int argc, char* argv[]) {

    if (argc < 2) {
        std::println(std::cerr, "error: no input files");
        return 1;
    }

    const std::string fileName{ argv[1] };
    if (!std::filesystem::exists(fileName)) {
        std::println(std::cerr, "error: `{}` does not exist", fileName);
        return 1;
    }

    std::ifstream file{ fileName, std::ios::binary };
    if (!file.is_open()) {
        std::println(std::cerr, "error: could not open `{}`", fileName);
        return 1;
    }

    if (!jxxu::containsJXXBytecode(file)) {
        std::println(std::cerr, "error: `{}` does not contains J++ bytecode", fileName);
        return 1;
    }

    file.seekg(jxxu::info::HEADER_SIZE, std::ios::beg);

    jxxvm::ConstantPool constants{ file };
    std::uint16_t intVariableCount = parseIntVariableCount(file);
    auto bytecode = parseBytecode(file);

    try {
        jxxvm::VirtualMachine::run(bytecode, constants, intVariableCount);
    }

    catch (std::exception& e) {
        std::println("{}", e.what());
    }

    return 0;
}
