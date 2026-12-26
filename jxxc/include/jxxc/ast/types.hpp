#pragma once

#include "../tokens.hpp"
#include "../visitor/interfaces.hpp"

namespace jxxc::ast {

struct Type {
    virtual ~Type() = default;
    explicit Type() = default;

    explicit Type(const Type&) = delete;
    Type operator=(const Type&) = delete;

    explicit Type(Type&&) = delete;
    Type operator=(Type&&) = delete;

    virtual void accept(visitor::TypeVisitor&) const = 0;
};

struct TypeName : public Type {
    const Token name;

    explicit TypeName(Token name)
        : name{ name } {
    }

    void accept(visitor::TypeVisitor& v) const override {
        v.visit(*this);
    }
};

} // namespace jxxc::ast
