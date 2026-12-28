#pragma once

#include "../tokens.hpp"
#include "../visitor/interfaces.hpp"
#include "forwards.hpp"
#include "types.hpp"

namespace jxxc::ast {

struct Expression {
    virtual ~Expression() = default;
    explicit Expression() = default;

    explicit Expression(const Expression&) = delete;
    Expression& operator=(const Expression&) = delete;

    explicit Expression(Expression&&) = delete;
    Expression& operator=(Expression&&) = delete;

    virtual void accept(visitor::ExpressionVisitor&) const = 0;
};

struct InvalidExpression : public Expression {
    const Token error;

    inline explicit InvalidExpression(Token error)
        : error{ error } {
    }

    inline void accept(visitor::ExpressionVisitor& v) const override {
        v.visit(*this);
    }
};

struct LiteralExpression : public Expression {
    const Token literal;

    inline explicit LiteralExpression(Token literal)
        : literal{ literal } {
    }

    inline void accept(visitor::ExpressionVisitor& v) const override {
        v.visit(*this);
    }
};

struct VariableExpression : public Expression {
    const Token name;

    inline explicit VariableExpression(Token name)
        : name{ name } {
    }

    inline void accept(visitor::ExpressionVisitor& v) const override {
        v.visit(*this);
    }
};

struct BinaryExpression : public Expression {
    const Token operation;
    const Expression* leftOperand;
    const Expression* rightOperand;

    inline explicit BinaryExpression(Token operation, const Expression* left, const Expression* right)
        : operation{ operation }
        , leftOperand{ left }
        , rightOperand{ right } {
    }

    inline ~BinaryExpression() override {
        delete leftOperand;
        delete rightOperand;
    }

    inline void accept(visitor::ExpressionVisitor& v) const override {
        v.visit(*this);
    }
};

struct UnaryExpression : public Expression {
    const Token operation;
    const Expression* operand;

    inline explicit UnaryExpression(Token operation, const Expression* operand)
        : operation{ operation }
        , operand{ operand } {
    }

    inline ~UnaryExpression() override {
        delete operand;
    }

    inline void accept(visitor::ExpressionVisitor& v) const override {
        v.visit(*this);
    }
};

struct VariableDeclaringExpression : public Expression {
    const Type* type;
    const Token name;
    const Expression* initializer;

    inline explicit VariableDeclaringExpression(const Type* type, Token name, const Expression* initializer)
        : type{ type }
        , name{ name }
        , initializer{ initializer } {
    }

    inline ~VariableDeclaringExpression() override {
        delete type;
        delete initializer;
    }

    inline void accept(visitor::ExpressionVisitor& v) const override {
        v.visit(*this);
    }
};

} // namespace jxxc::ast
