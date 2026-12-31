#pragma once

#include <cstddef>
#include <optional>
#include <source_location>
#include <vector>

#include "ast/types.hpp"
#include "lexeme_pool.hpp"
#include "type_pool.hpp"

namespace jxxc {

struct Variable {
    const Token name{};
    const ast::TypeName* type{};
    const std::uint16_t index;
};

class LocalVariables {
    struct Scope {
        Scope* parent{ nullptr };
        std::vector<Scope*> scopes;

        std::vector<Variable> variables;

        ~Scope() {
            for (Scope* scope : scopes) {
                delete scope;
            }
        }
    };

    Scope* global{ new Scope };
    Scope* current{ global };

    const TypePool& types;
    std::size_t intVariableCounter{ 0 };

    const std::size_t tabLength{ 4 };
    std::size_t tabDepth{ 0 };

public:
    explicit LocalVariables(const TypePool&);

    ~LocalVariables() {
        delete global;
    }

    std::size_t intVariableCount() const;

    void add(Token, const ast::TypeName*);

    bool has(std::size_t) const;
    bool hasWithinCurrent(std::size_t) const;

    auto findVariable(std::size_t) const -> std::optional<Variable>;

    void beginScope();
    void endScope();

    void goDownTo(std::size_t);
    void goUp();

    void print(const LexemePool&);

private:
    auto findVariable(std::size_t, Scope*) const -> std::optional<Variable>;

    void print(Scope*, const LexemePool&);
};

} // namespace jxxc
