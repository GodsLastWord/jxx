#pragma once

#include <vector>
#include <memory>

#include "ast/types.hpp"

namespace jxxc {

class TypePool {
    static const std::vector<std::unique_ptr<ast::TypeName>> PREDEFINED_TYPES;
    std::vector<const ast::TypeName*> types;

public:
    explicit TypePool();
    
    auto get(std::size_t) const -> const ast::Type*;
    bool isType(std::size_t) const;
};

}
