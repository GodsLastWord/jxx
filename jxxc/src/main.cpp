#include <cstdint>
#include <filesystem>
#include <fstream>
#include <string>

#include "jxxc/constant_pool.hpp"
#include "jxxc/error_formatter.hpp"
#include "jxxc/lexeme_pool.hpp"
#include "jxxc/parser.hpp"
#include "jxxc/source_text.hpp"
#include "jxxc/type_pool.hpp"
#include "jxxc/visitor/ast_printer.hpp"
#include "jxxc/visitor/statement_compiler.hpp"

#include "jxxu/bytecode.hpp"
#include "jxxu/bytes_from_x.hpp"

std::vector<std::uint8_t> compileConstantPool(const jxxc::ConstantPool& constantPool, const jxxc::LexemePool& lexemes) {
    std::vector<std::uint8_t> bytecode;

    auto constantNumber = jxxu::bytesFrom<std::uint32_t>(constantPool.constants().size());
    // bytecode.append_range(constantNumber);
    bytecode.insert(bytecode.end(), constantNumber.begin(), constantNumber.end());

    for (auto& constant : constantPool.constants()) {
        bytecode.push_back(constant.type);

        switch (constant.type) {
            case jxxu::ConstantType::INT: {
                auto bytes = jxxu::bytesFrom<std::int32_t>(std::stoi(lexemes.get(constant.lexeme)));
                // bytecode.append_range(bytes);
                bytecode.insert(bytecode.end(), bytes.begin(), bytes.end());
            }
        }
    }

    return bytecode;
}

int main(int argc, char* argv[]) try {

    if (argc < 2) {
        jxxc::ErrorFormatter::fatal("no input files");
        return 1;
    }

    const std::string fileName{ argv[1] };
    if (!std::filesystem::exists(fileName)) {
        jxxc::ErrorFormatter::fatal("`{}` does not exist", fileName);
        return 1;
    }

    jxxc::SourceText source{ fileName };
    if (!source.isOpen()) {
        jxxc::ErrorFormatter::fatal("`{}` could not be opened", fileName);
        return 1;
    }

    jxxc::LexemePool lexemes;
    jxxc::ConstantPool constants;
    jxxc::TypePool types;
    jxxc::LocalVariables variables{ types };
    jxxc::ErrorFormatter errfmt{ source, lexemes };

    auto tree = jxxc::Parser::parse({ source, errfmt, lexemes, constants, types, variables });

    if (errfmt.hadErrors()) {
        return 1;
    }

    jxxc::visitor::ASTPrinter printer{ lexemes };
    printer.visit(*tree);

    std::println("--- VARIABLES ---");
    variables.print(lexemes);

    {
        std::ofstream file{ fileName + ".bxx", std::ios::binary };

        if (!file.is_open()) {
            jxxc::ErrorFormatter::fatal("could not create `{}.bxx`", fileName);
            return 1;
        }

        // COMPILING
        // header
        auto magicNumber = jxxu::bytesFrom(jxxu::info::MAGIC_NUMBER);
        auto majorVersion = jxxu::bytesFrom(jxxu::info::MAJOR_VERSION);
        auto minorVersion = jxxu::bytesFrom(jxxu::info::MINOR_VERSION);

        // constant pool
        std::vector<std::uint8_t> constantPoolBytecode = compileConstantPool(constants, lexemes);

        // int variable count
        auto intVariableCount = jxxu::bytesFrom<std::uint16_t>(variables.intVariableCount());

        // bytecode
        std::vector<std::uint8_t> bytecode = jxxc::visitor::StatementCompiler::compile(*tree, constants, variables, lexemes, errfmt);
        auto bytecodeSize = jxxu::bytesFrom<std::uint32_t>(bytecode.size());

        // WRITING
        // header
        file.write(reinterpret_cast<const char*>(magicNumber.data()), magicNumber.size());                   // magic number
        file.write(reinterpret_cast<const char*>(majorVersion.data()), majorVersion.size());                 // major version
        file.write(reinterpret_cast<const char*>(minorVersion.data()), minorVersion.size());                 // minor version

        // constant pool
        file.write(reinterpret_cast<const char*>(constantPoolBytecode.data()), constantPoolBytecode.size()); // constant pool (size is added in compileConstantPool)

        // int variable count
        file.write(reinterpret_cast<const char*>(intVariableCount.data()), intVariableCount.size());

        // bytecode
        file.write(reinterpret_cast<const char*>(bytecodeSize.data()), bytecodeSize.size());                 // bytecode size
        file.write(reinterpret_cast<const char*>(bytecode.data()), bytecode.size());                         // bytecode
    }

    return 0;
}

catch (std::exception& e) {
    std::println("exception was thrown: {}", e.what());
    return 1;
}
