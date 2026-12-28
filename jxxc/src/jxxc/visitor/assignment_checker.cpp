#include "jxxc/visitor/assignment_checker.hpp"

#include "jxxc/ast/expressions.hpp"
#include "jxxc/error_formatter.hpp"

namespace jxxc::visitor {

AssignmentChecker::AssignmentChecker(ErrorFormatter& errfmt)
    : errfmt{ errfmt } {
}

bool AssignmentChecker::checkForCorrectness(const ast::Expression& expr, ErrorFormatter& errfmt) {
    AssignmentChecker checker{ errfmt };
    checker.visit(expr);
    return checker.correctness;
}

void AssignmentChecker::visit(const ast::Expression& expr) {
    if (!correctness)
        return;

    expr.accept(*this);
}

void AssignmentChecker::visit(const ast::InvalidExpression& expr) {
    errfmt.error(expr.error, "an invalid operand was found");
    correctness = false;
}

void AssignmentChecker::visit(const ast::LiteralExpression& expr) {
    if (assignment) {
        errfmt.error(expr.literal, "a value cannot be assigned to a literal");
        correctness = false;
    }
}

void AssignmentChecker::visit(const ast::VariableExpression& expr) {
    // . . .
}

void AssignmentChecker::visit(const ast::BinaryExpression& expr) {

    if (assignment) {
        errfmt.error(expr.operation, "a value cannot be assigned to an expression");
        correctness = false;
        return;
    }

    if (isAssignmentOperator(expr.operation.kind)) {
        assignment = true;
    }

    expr.leftOperand->accept(*this);

    assignment = false;
    expr.rightOperand->accept(*this);
}

void AssignmentChecker::visit(const ast::UnaryExpression& expr) {
    if (assignment) {
        errfmt.error(expr.operation, "a value cannot be assigned to an expression");
        correctness = false;
        return;
    }

    expr.operand->accept(*this);
}

void AssignmentChecker::visit(const ast::VariableDeclaringExpression& expr) {
    expr.initializer->accept(*this);
}

bool AssignmentChecker::isAssignmentOperator(Token::Kind kind) {
    switch (kind) {
        case Token::Kind::ASSIGN:
            return true;
        default:
            return false;
    }
}

} // namespace jxxc::visitor
