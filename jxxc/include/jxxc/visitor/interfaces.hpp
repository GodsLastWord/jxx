#pragma once

#include "../ast/forwards.hpp"

namespace jxxc::visitor {

struct ExpressionVisitor {
    virtual ~ExpressionVisitor() = default;
    explicit ExpressionVisitor() = default;

    explicit ExpressionVisitor(const ExpressionVisitor&) = delete;
    ExpressionVisitor& operator=(const ExpressionVisitor&) = delete;

    explicit ExpressionVisitor(ExpressionVisitor&&) = delete;
    ExpressionVisitor& operator=(ExpressionVisitor&&) = delete;

    virtual void visit(const ast::Expression&) = 0;
    virtual void visit(const ast::InvalidExpression&) = 0;
    virtual void visit(const ast::LiteralExpression&) = 0;
    virtual void visit(const ast::VariableExpression&) = 0;
    virtual void visit(const ast::BinaryExpression&) = 0;
    virtual void visit(const ast::UnaryExpression&) = 0;
    virtual void visit(const ast::VariableDeclaringExpression&) = 0;
};

struct StatementVisitor {
    virtual ~StatementVisitor() = default;
    explicit StatementVisitor() = default;

    explicit StatementVisitor(const StatementVisitor&) = delete;
    StatementVisitor& operator=(const StatementVisitor&) = delete;

    explicit StatementVisitor(StatementVisitor&&) = delete;
    StatementVisitor& operator=(StatementVisitor&&) = delete;

    virtual void visit(const ast::Statement&) = 0;
    virtual void visit(const ast::InvalidStatement&) = 0;
    virtual void visit(const ast::ExpressionStatement&) = 0;
    virtual void visit(const ast::BlockStatement&) = 0;
    virtual void visit(const ast::IfStatement&) = 0;
    virtual void visit(const ast::IfElseStatement&) = 0;
    virtual void visit(const ast::WhileStatement&) = 0;
    virtual void visit(const ast::ForStatement&) = 0;
};

struct TypeVisitor {
    virtual ~TypeVisitor() = default;
    explicit TypeVisitor() = default;

    explicit TypeVisitor(const TypeVisitor&) = delete;
    TypeVisitor& operator=(const TypeVisitor&) = delete;

    explicit TypeVisitor(TypeVisitor&&) = delete;
    TypeVisitor& operator=(TypeVisitor&&) = delete;

    virtual void visit(const ast::Type&) = 0;
    virtual void visit(const ast::TypeName&) = 0;
};

struct ASTVisitor : public ExpressionVisitor, public StatementVisitor, public TypeVisitor {
    virtual ~ASTVisitor() = default;
    explicit ASTVisitor() = default;

    explicit ASTVisitor(const ASTVisitor&) = delete;
    ASTVisitor& operator=(const ASTVisitor&) = delete;

    explicit ASTVisitor(ASTVisitor&&) = delete;
    ASTVisitor& operator=(ASTVisitor&&) = delete;
};

} // namespace jxxc::visitor
