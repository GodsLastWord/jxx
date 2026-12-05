#pragma once

#include <cstdint>
#include <vector>

#include "../ast/statements.hpp"
#include "../constant_pool.hpp"
#include "../error_formatter.hpp"
#include "../lexeme_pool.hpp"
#include "interfaces.hpp"

namespace jxxc::visitor {

class StatementCompiler : private StatementVisitor {
    std::vector<std::uint8_t> bytecode;

    const ConstantPool& constants;
    const LexemePool& lexemes;
    ErrorFormatter& errfmt;

    StatementCompiler(const ConstantPool&, const LexemePool&, ErrorFormatter&);

public:
    static auto compile(const ast::Statement&, const ConstantPool&, const LexemePool&, ErrorFormatter&) -> std::vector<std::uint8_t>;

private:
    void visit(const ast::Statement&) override;
    void visit(const ast::InvalidStatement&) override;
    void visit(const ast::ExpressionStatement&) override;
    void visit(const ast::BlockStatement&) override;
};

} // namespace jxxc::visitor
