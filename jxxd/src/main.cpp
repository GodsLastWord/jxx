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

std::vector<jxxd::Constant> parseConstantPool(std::ifstream& file) {
    std::vector<jxxd::Constant> constants;

    std::uint32_t constantPoolSize = jxxu::getValue<std::uint32_t>(file);

    for (std::size_t i = 0; i < constantPoolSize; i++) {
        switch (file.get()) {
            case jxxu::ConstantType::INT: {
                constants.emplace_back(jxxu::getValue<std::int32_t>(file));
            }
        }
    }

    return constants;
}

void skipVariableCounts(std::ifstream& file) {
    file.ignore(2);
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
    const std::uint32_t bytecodeSize = jxxu::getValue<std::uint32_t>(file);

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
                    jxxu::bytesTo<std::uint16_t>({ bytecode[i + 1], bytecode[i + 2] }));
                i += 3;
                break;

            case jxxu::BytecodeInstruction::JUMP: {
                auto index = jxxu::bytesTo<std::int16_t>({ bytecode[i + 1], bytecode[i + 2] });
                std::println("JUMP {}:", i + (index > 0 ? index + 3 : index - 3));
                i += 3;
                break;
            }

            case jxxu::BytecodeInstruction::JUMP_IF_FALSE: {
                auto index = jxxu::bytesTo<std::int16_t>({ bytecode[i + 1], bytecode[i + 2] });
                std::println("JUMP_IF_FALSE {}:", i + (index > 0 ? index + 3 : index - 3));
                i += 3;
                break;
            }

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

            case jxxu::BytecodeInstruction::INT_MOD:
                std::println("INT_MOD");
                i++;
                break;

            case jxxu::BytecodeInstruction::INT_NEG:
                std::println("INT_NEG");
                i++;
                break;

            case jxxu::BytecodeInstruction::INT_LT:
                std::println("INT_LT");
                i++;
                break;

            case jxxu::BytecodeInstruction::INT_GT:
                std::println("INT_GT");
                i++;
                break;

            case jxxu::BytecodeInstruction::INT_EQ:
                std::println("INT_EQ");
                i++;
                break;

            case jxxu::BytecodeInstruction::INT_NOT:
                std::println("INT_NOT");
                i++;
                break;

            case jxxu::BytecodeInstruction::INT_AND:
                std::println("INT_AND");
                i++;
                break;

            case jxxu::BytecodeInstruction::INT_OR:
                std::println("INT_OR");
                i++;
                break;

            case jxxu::BytecodeInstruction::INT_STORE:
                std::println(
                    "INT_STORE {}",
                    jxxu::bytesTo<std::uint16_t>({ bytecode[i + 1], bytecode[i + 2] }));
                i += 3;
                break;

            case jxxu::BytecodeInstruction::INT_LOAD:
                std::println(
                    "INT_LOAD {}",
                    jxxu::bytesTo<std::uint16_t>({ bytecode[i + 1], bytecode[i + 2] }));
                i += 3;
                break;

            default:
                std::println("UNKNOWN");
                i++;
        }
    }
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
        std::println(std::cerr, "error: `{}` does not contain J++ bytecode", fileName);
        return 1;
    }

    file.seekg(jxxu::info::HEADER_SIZE, std::ios::beg);

    auto constants = parseConstantPool(file);
    printConstantPool(constants);
    skipVariableCounts(file);
    printBytecode(parseBytecode(file));

    return 0;
}
