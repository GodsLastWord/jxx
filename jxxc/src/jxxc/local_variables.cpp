#include "jxxc/local_variables.hpp"

#include "jxxc/lexeme_pool.hpp"

#include <algorithm>
#include <print>

namespace jxxc {

LocalVariables::LocalVariables(const TypePool& types)
    : types{ types } {
}

std::size_t LocalVariables::intVariableCount() const {
    return intVariableCounter;
}

void LocalVariables::add(Token name, const ast::TypeName* type) {
    std::uint16_t index{};

    if (type->name.lexeme == types.get(TypePool::PredefinedType::INT)->name.lexeme) {
        index = intVariableCounter;
        intVariableCounter++;
    }

    current->variables.emplace_back(name, type, index);
}

bool LocalVariables::has(std::size_t name) const {
    return findVariable(name, current).has_value();
}

bool LocalVariables::hasWithinCurrent(std::size_t name) const {

    // clang-format off
    auto it = std::find_if(
        current->variables.begin(),
        current->variables.end(),
        [name](auto& v) -> bool {
            return v.name.lexeme == name;
        }
    );
    // clang-format on

    if (it != current->variables.end()) {
        return true;
    }

    return false;
}

auto LocalVariables::findVariable(std::size_t name) const -> std::optional<Variable> {
    return findVariable(name, current);
}

void LocalVariables::beginScope() {
    current->scopes.push_back(new Scope);
    current->scopes.back()->parent = current;
    current = current->scopes.back();
}

void LocalVariables::endScope() {
    current = current->parent;
}

void LocalVariables::goDownTo(std::size_t index) {
    if (index >= current->scopes.size()) {
        // clang-format off
        throw std::runtime_error(
            std::format(
                "jxxc::LocalVariables::goDownTo: index >= current->scopes.size() ({} >= {})",
                index,
                current->scopes.size()
            )
        );
        // clang-format on
    }

    current = current->scopes[index];
}

void LocalVariables::goUp() {
    current = current->parent;
}

void LocalVariables::print(const LexemePool& lexemes) {
    print(global, lexemes);
}

auto LocalVariables::findVariable(std::size_t name, Scope* scope) const -> std::optional<Variable> {
    if (scope == nullptr) {
        return std::nullopt;
    }

    // clang-format off
    auto it = std::find_if(
        scope->variables.begin(),
        scope->variables.end(),
        [name](auto& v) -> bool {
            return v.name.lexeme == name;
        }
    );
    // clang-format on

    if (it != scope->variables.end()) {
        return *it;
    }

    return findVariable(name, scope->parent);
}

void LocalVariables::print(Scope* scope, const LexemePool& lexemes) {
    std::println("{:{}}{{", "", tabDepth * tabLength);
    tabDepth++;

    for (Variable& v : scope->variables) {
        std::println("{:{}}{} {}", "", tabDepth * tabLength, lexemes.get(v.type->name.lexeme), lexemes.get(v.name.lexeme));
    }

    for (Scope* subscope : scope->scopes) {
        print(subscope, lexemes);
    }

    tabDepth--;
    std::println("{:{}}}}", "", tabDepth * tabLength);
}

} // namespace jxxc
