#include "jxxc/local_variables.hpp"
#include "jxxc/lexeme_pool.hpp"

#include <algorithm>
#include <print>

namespace jxxc {

void LocalVariables::add(Token name, const ast::TypeName* type) {
    current->variables.emplace_back(name, type);
}

bool LocalVariables::has(std::size_t name) {
    return findVariable(name, current).has_value();
}

bool LocalVariables::hasWithinCurrent(std::size_t name) {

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

auto LocalVariables::findVariable(std::size_t name) -> std::optional<Variable> {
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

void LocalVariables::print(const LexemePool& lexemes) {
    print(global, lexemes);
}

auto LocalVariables::findVariable(std::size_t name, Scope* scope) -> std::optional<Variable> {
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
