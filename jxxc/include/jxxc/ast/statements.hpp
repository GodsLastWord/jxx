#pragma once

#include <vector>

#include "../tokens.hpp"
#include "../visitor/interfaces.hpp"
#include "expressions.hpp"
#include "forwards.hpp"

namespace jxxc::ast {

struct Statement {
    explicit Statement() = default;
    virtual ~Statement() = default;

    explicit Statement(const Statement&) = delete;
    Statement& operator=(const Statement&) = delete;

    explicit Statement(Statement&&) = delete;
    Statement& operator=(Statement&&) = delete;

    virtual void accept(visitor::StatementVisitor&) const = 0;
};

struct InvalidStatement : public Statement {
    const Token error;

    explicit InvalidStatement(Token error)
        : error{ error } {
    }

    void accept(visitor::StatementVisitor& v) const override {
        v.visit(*this);
    }
};

struct ExpressionStatement : public Statement {
    const Expression* expression;

    explicit ExpressionStatement(const Expression* expression)
        : expression{ expression } {
    }

    ~ExpressionStatement() override {
        delete expression;
    }

    void accept(visitor::StatementVisitor& v) const override {
        v.visit(*this);
    }
};

struct BlockStatement : public Statement {
    const std::vector<Statement*> statements;

    explicit BlockStatement(std::vector<Statement*>&& statements)
        : statements{ std::move(statements) } {
    }

    ~BlockStatement() override {
        for (Statement* s : statements) {
            delete s;
        }
    }

    void accept(visitor::StatementVisitor& v) const override {
        v.visit(*this);
    }
};

struct IfStatement : public Statement {
    const Expression* condition;
    const Statement* thenBody;

    inline explicit IfStatement(const Expression* condition, const Statement* thenBody)
        : condition{ condition }
        , thenBody{ thenBody } {
    }

    inline ~IfStatement() override {
        delete condition;
        delete thenBody;
    }

    inline void accept(visitor::StatementVisitor& v) const override {
        v.visit(*this);
    }
};

struct IfElseStatement : public Statement {
    const Expression* condition;
    const Statement* thenBody;
    const Statement* elseBody;

    inline explicit IfElseStatement(const Expression* condition, const Statement* thenBody, const Statement* elseBody)
        : condition{ condition }
        , thenBody{ thenBody }
        , elseBody{ elseBody } {
    }

    inline ~IfElseStatement() override {
        delete condition;
        delete thenBody;
        delete elseBody;
    }

    inline void accept(visitor::StatementVisitor& v) const override {
        v.visit(*this);
    }
};

struct WhileStatement : public Statement {
    const Expression* condition;
    const Statement* body;

    inline explicit WhileStatement(const Expression* condition, const Statement* body)
        : condition{ condition }
        , body{ body } {
    }

    inline ~WhileStatement() override {
        delete condition;
        delete body;
    }

    inline void accept(visitor::StatementVisitor& v) const override {
        v.visit(*this);
    }
};

struct ForStatement : public Statement {
    const Expression* initialization;
    const Expression* condition;
    const Expression* iteration;
    const Statement* body;

    inline explicit ForStatement(const Expression* initialization, const Expression* condition, const Expression* iteration, const Statement* body)
        : initialization{ initialization }
        , condition{ condition }
        , iteration{ iteration }
        , body{ body } {
    }

    inline ~ForStatement() override {
        delete initialization;
        delete condition;
        delete iteration;
        delete body;
    }

    inline void accept(visitor::StatementVisitor& v) const override {
        v.visit(*this);
    }
};

} // namespace jxxc::ast
