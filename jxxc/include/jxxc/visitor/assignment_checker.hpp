#pragma once

#include "interfaces.hpp"
#include "../tokens.hpp"
#include "../error_formatter.hpp"

namespace jxxc::visitor {

class AssignmentChecker : private ExpressionVisitor {
    bool assignment{ false };
    bool correctness{ true };

    ErrorFormatter& errfmt;

    explicit AssignmentChecker(ErrorFormatter&);

public:
    static bool checkForCorrectness(const ast::Expression&, ErrorFormatter&);

private:
    void visit(const ast::Expression&) override;
    void visit(const ast::InvalidExpression&) override;
    void visit(const ast::LiteralExpression&) override;
    void visit(const ast::VariableExpression&) override;
    void visit(const ast::BinaryExpression&) override;
    void visit(const ast::UnaryExpression&) override;
    void visit(const ast::VariableDeclaringExpression&) override;

    bool isAssignmentOperator(Token::Kind);
};

} // namespace jxxc::visitor
