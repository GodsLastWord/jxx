#include <array>
#include <cstdint>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <print>
#include <utility>
#include <vector>

#include "jxxd/constant_pool.hpp"

#include "jxxu/bytecode.hpp"
#include "jxxu/bytes_to_x.hpp"

template<typename T>
T get(std::ifstream& file) {
    std::array<std::uint8_t, sizeof(T)> bytes;
    file.read(reinterpret_cast<char*>(bytes.data()), bytes.size());
    return jxxu::bytesTo<T>(bytes);
}

std::vector<jxxd::Constant> parseConstantPool(std::ifstream& file) {
    std::vector<jxxd::Constant> constants;

    std::uint32_t constantPoolSize = get<std::uint32_t>(file);

    for (std::size_t i = 0; i < constantPoolSize; i++) {
        switch (file.get()) {
            case jxxu::ConstantType::INT: {
                constants.emplace_back(get<std::int32_t>(file));
            }
        }
    }

    return constants;
}

void printConstantPool(const std::vector<jxxd::Constant>& constants) {
    std::println("-- Constant Pool --");

    const std::size_t indexLiteralLength = std::to_string(constants.size()).length();
    const std::size_t indexAlignment = indexLiteralLength < 5 ? 5 : indexLiteralLength + 2;

    for (std::size_t i = 0; i < constants.size(); i++) {
        std::print("{:>{}} = ", std::format("#{}", i), indexAlignment);

        switch (constants[i].type) {
            case jxxu::ConstantType::NO_CONSTANT:
                std::println("no constant");
                break;
            case jxxu::ConstantType::INT:
                std::println("{:<20} {}", "int", constants[i].intValue);
                break;
            default:
                std::println("unkown");
        }
    }
}

std::vector<std::uint8_t> parseBytecode(std::ifstream& file) {
    const std::uint32_t bytecodeSize = get<std::uint32_t>(file);

    std::vector<std::uint8_t> bytecode;
    bytecode.resize(bytecodeSize);

    file.read(reinterpret_cast<char*>(bytecode.data()), bytecodeSize);

    return bytecode;
}

void printBytecode(const std::vector<std::uint8_t>& bytecode) {
    std::println("-- Bytecode --");

    const std::size_t indexLiteralLength = std::to_string(bytecode.size()).length();
    const std::size_t indexAlignment = indexLiteralLength < 5 ? 5 : indexLiteralLength + 2;

    for (std::size_t i = 0; i < bytecode.size();) {
        std::print("{:>{}}: ", i, indexAlignment);

        switch (bytecode[i]) {
            case jxxu::BytecodeInstruction::NO_INSTRUCTION:
                std::println("NO_INSTRUCTION");
                i++;
                break;
            case jxxu::BytecodeInstruction::LOAD_CONSTANT:
                std::println(
                    "LOAD_CONSTANT #{}",
                    jxxu::bytesTo<std::uint16_t>({ bytecode[i + 1], bytecode[i + 2] })
                );
                i += 3;
                break;
            case jxxu::BytecodeInstruction::INT_ADD:
                std::println("INT_ADD");
                i++;
                break;
            case jxxu::BytecodeInstruction::INT_SUB:
                std::println("INT_SUB");
                i++;
                break;
            case jxxu::BytecodeInstruction::INT_MUL:
                std::println("INT_MUL");
                i++;
                break;
            case jxxu::BytecodeInstruction::INT_DIV:
                std::println("INT_DIV");
                i++;
                break;
            case jxxu::BytecodeInstruction::INT_NEG:
                std::println("INT_NEG");
                i++;
                break;
            default:
                std::println("UNKNOWN");
                i++;
        }
    }
}

bool containsJXXBytecode(std::ifstream& file, const std::string& fileName) {
    file.seekg(0, std::ios::beg);

    using TypeOfMagicNumber = std::remove_const_t<decltype(jxxu::info::MAGIC_NUMBER)>;

    std::uint32_t magicNumber = get<TypeOfMagicNumber>(file);

    if (magicNumber != jxxu::info::MAGIC_NUMBER) {
        std::println(std::cerr, "error: `{}` does not contain J++ bytecode", fileName);
        return false;
    }

    // TODO: check versions

    return true;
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

    if (!containsJXXBytecode(file, fileName)) {
        return 1;
    }

    file.seekg(jxxu::info::HEADER_SIZE, std::ios::beg);

    auto constants = parseConstantPool(file);
    printConstantPool(constants);
    printBytecode(parseBytecode(file));

    return 0;
}
