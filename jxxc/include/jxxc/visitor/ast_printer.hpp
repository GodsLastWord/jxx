#pragma once

#include <iostream>
#include <print>

#include "../ast/expressions.hpp"
#include "../ast/statements.hpp"
#include "../lexeme_pool.hpp"
#include "interfaces.hpp"

namespace jxxc::visitor {

class ASTPrinter : public ASTVisitor {
    std::size_t tabDepth{ 0 };
    const std::size_t tabLength{};

    const LexemePool& lexemes;
    std::ostream& out;

public:
    explicit ASTPrinter(const LexemePool& lexemes, std::size_t tabLength = 4, std::ostream& out = std::cout)
        : tabLength{ tabLength }
        , lexemes{ lexemes }
        , out{ out } {
    }

    void visit(const ast::Expression&) override;
    void visit(const ast::InvalidExpression&) override;
    void visit(const ast::LiteralExpression&) override;
    void visit(const ast::VariableExpression&) override;
    void visit(const ast::BinaryExpression&) override;
    void visit(const ast::UnaryExpression&) override;
    void visit(const ast::VariableDeclaringExpression&) override;

    void visit(const ast::Statement&) override;
    void visit(const ast::InvalidStatement&) override;
    void visit(const ast::ExpressionStatement&) override;
    void visit(const ast::BlockStatement&) override;
    void visit(const ast::IfStatement&) override;
    void visit(const ast::IfElseStatement&) override;
    void visit(const ast::WhileStatement&) override;
    void visit(const ast::ForStatement&) override;

    void visit(const ast::Type&) override;
    void visit(const ast::TypeName&) override;

public:
    template<typename... Arguments>
    void print(std::format_string<Arguments...> message, Arguments&&... arguments) {
        // clang-format off
        std::println(
            out,
            "{:>{}}{}",
            "",
            tabLength * tabDepth,
            std::format(
                message,
                std::forward<Arguments>(arguments)...
            )
        );
        // clang-format on
    }
};

} // namespace jxxc::visitor
