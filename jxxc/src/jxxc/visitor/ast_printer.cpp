#include "jxxc/visitor/ast_printer.hpp"
#include "jxxc/ast/expressions.hpp"
#include "jxxc/ast/statements.hpp"
#include "jxxc/ast/types.hpp"

namespace jxxc::visitor {

void ASTPrinter::visit(const ast::Expression& expr) {
    expr.accept(*this);
}

void ASTPrinter::visit(const ast::InvalidExpression& expr) {
    print("(invalid `{}`)", lexemes.get(expr.error.lexeme));
}

void ASTPrinter::visit(const ast::LiteralExpression& expr) {
    print("(literal `{}`)", lexemes.get(expr.literal.lexeme));
}

void ASTPrinter::visit(const ast::VariableExpression& expr) {
    print("(variable `{}`)", lexemes.get(expr.name.lexeme));
}

void ASTPrinter::visit(const ast::BinaryExpression& expr) {
    print("(binary `{}`", lexemes.get(expr.operation.lexeme));

    tabDepth++;
    expr.leftOperand->accept(*this);
    expr.rightOperand->accept(*this);
    tabDepth--;

    print(")");
}

void ASTPrinter::visit(const ast::UnaryExpression& expr) {
    print("(unary `{}`", lexemes.get(expr.operation.lexeme));

    tabDepth++;
    expr.operand->accept(*this);
    tabDepth--;

    print(")");
}

void ASTPrinter::visit(const ast::VariableDeclaringExpression& expr) {
    print("(declare `{}`", lexemes.get(expr.name.lexeme));

    tabDepth++;
    expr.type->accept(*this);
    expr.initializer->accept(*this);
    tabDepth--;

    print(")");
}

void ASTPrinter::visit(const ast::Statement& stmt) {
    stmt.accept(*this);
}

void ASTPrinter::visit(const ast::InvalidStatement& stmt) {
    print("(invalid `{}`)", lexemes.get(stmt.error.lexeme));
}

void ASTPrinter::visit(const ast::ExpressionStatement& stmt) {
    print("(expression");

    tabDepth++;
    stmt.expression->accept(*this);
    tabDepth--;

    print(")");
}

void ASTPrinter::visit(const ast::BlockStatement& stmt) {
    print("(block");

    tabDepth++;
    for (const ast::Statement* s : stmt.statements) {
        s->accept(*this);
    }
    tabDepth--;

    print(")");
}

void ASTPrinter::visit(const ast::IfStatement& stmt) {
    print("(if");

    tabDepth++;
    stmt.condition->accept(*this);
    stmt.thenBody->accept(*this);
    tabDepth--;

    print(")");
}

void ASTPrinter::visit(const ast::IfElseStatement& stmt) {
    print("(if");

    tabDepth++;
    stmt.condition->accept(*this);
    stmt.thenBody->accept(*this);
    stmt.elseBody->accept(*this);
    tabDepth--;

    print(")");
}

void ASTPrinter::visit(const ast::WhileStatement& stmt) {
    print("(while");

    tabDepth++;
    stmt.condition->accept(*this);
    stmt.body->accept(*this);
    tabDepth--;

    print(")");
}

void ASTPrinter::visit(const ast::ForStatement& stmt) {
    print("(for");

    tabDepth++;
    stmt.initialization->accept(*this);
    stmt.condition->accept(*this);
    stmt.iteration->accept(*this);
    stmt.body->accept(*this);
    tabDepth--;

    print(")");
}

void ASTPrinter::visit(const ast::Type& type) {
    type.accept(*this);
}

void ASTPrinter::visit(const ast::TypeName& type) {
    print("(type `{}`)", lexemes.get(type.name.lexeme));
}

} // namespace jxxc::visitor
