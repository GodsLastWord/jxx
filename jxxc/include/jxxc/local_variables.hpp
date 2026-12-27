#pragma once

#include <cstddef>
#include <vector>
#include <optional>

#include "ast/types.hpp"
#include "jxxc/lexeme_pool.hpp"

namespace jxxc {

struct Variable {
    const Token name{};
    const ast::TypeName* type{};
};

class LocalVariables {
    struct Scope {
        Scope* parent{};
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

    const std::size_t tabLength{ 4 };
    std::size_t tabDepth{ 0 };

public:
    explicit LocalVariables() = default;

    ~LocalVariables() {
        delete global;
    }

    void add(Token, const ast::TypeName*);

    bool has(std::size_t);
    bool hasWithinCurrent(std::size_t);
    auto findVariable(std::size_t) -> std::optional<Variable>;

    void beginScope();
    void endScope();
    
    void print(const LexemePool&);

private:
    auto findVariable(std::size_t, Scope*) -> std::optional<Variable>;

    void print(Scope*, const LexemePool&);
};

} // namespace jxxc
