#pragma once

#include <cstdint>
#include <vector>

#include "../ast/statements.hpp"
#include "../constant_pool.hpp"
#include "../error_formatter.hpp"
#include "../lexeme_pool.hpp"
#include "../local_variables.hpp"
#include "interfaces.hpp"

namespace jxxc::visitor {

class StatementCompiler : private StatementVisitor {
    std::vector<std::uint8_t> bytecode;

    std::size_t currentSubscopeIndex{ 0 };

    const ConstantPool& constants;
    const LexemePool& lexemes;
    LocalVariables& variables;
    ErrorFormatter& errfmt;

    StatementCompiler(const ConstantPool&, LocalVariables&, const LexemePool&, ErrorFormatter&);

public:
    static auto compile(const ast::Statement&, const ConstantPool&, LocalVariables&, const LexemePool&, ErrorFormatter&) -> std::vector<std::uint8_t>;

private:
    void visit(const ast::Statement&) override;
    void visit(const ast::InvalidStatement&) override;
    void visit(const ast::ExpressionStatement&) override;
    void visit(const ast::BlockStatement&) override;
    void visit(const ast::IfStatement&) override;
    void visit(const ast::IfElseStatement&) override;
    void visit(const ast::WhileStatement&) override;
    void visit(const ast::ForStatement&) override;

    auto compileExpression(const ast::Expression&) -> std::vector<std::uint8_t>;
    auto compileStatement(const ast::Statement&) -> std::vector<std::uint8_t>;

    void emitByte(std::uint8_t);
    void emit2Bytes(std::uint16_t);
    void emit2SignedBytes(std::int16_t);

    void append(const std::vector<std::uint8_t>&);
};

} // namespace jxxc::visitor
