#pragma once

#include <cstdint>
#include <vector>

#include "../constant_pool.hpp"
#include "../error_formatter.hpp"
#include "../lexeme_pool.hpp"
#include "../local_variables.hpp"
#include "interfaces.hpp"

namespace jxxc::visitor {

class ExpressionCompiler : private ExpressionVisitor {
    std::vector<std::uint8_t> bytecode;

    const ConstantPool& constants;
    const LexemePool& lexemes;
    const LocalVariables& variables;
    ErrorFormatter& errfmt;

    Token variableName;
    bool assignment{ false };

    ExpressionCompiler(const ConstantPool&, const LocalVariables&, const LexemePool&, ErrorFormatter&);

public:
    static auto compile(const ast::Expression&, const ConstantPool&, const LocalVariables&, const LexemePool&, ErrorFormatter&) -> std::vector<std::uint8_t>;

private:
    void visit(const ast::Expression&) override;
    void visit(const ast::InvalidExpression&) override;
    void visit(const ast::LiteralExpression&) override;
    void visit(const ast::VariableExpression&) override;
    void visit(const ast::BinaryExpression&) override;
    void visit(const ast::UnaryExpression&) override;
    void visit(const ast::VariableDeclaringExpression&) override;

    void emitByte(std::uint8_t);
    void emit2Bytes(std::uint16_t);

    bool isAssignment(Token::Kind);
    void compileAssignment(const ast::BinaryExpression&);
};

} // namespace jxxc::visitor
