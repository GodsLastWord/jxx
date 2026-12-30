#pragma once

#include <map>
#include <memory>
#include <vector>

#include "ast/types.hpp"

namespace jxxc {

class TypePool {
public:
    enum class PredefinedType {
        INT,
    };

private:
    static const std::map<PredefinedType, std::unique_ptr<ast::TypeName>> PREDEFINED_TYPES;
    std::vector<const ast::TypeName*> types;

public:
    explicit TypePool();

    auto get(std::size_t) const -> const ast::TypeName*;
    auto get(PredefinedType) const -> const ast::TypeName*;
    bool isType(std::size_t) const;
};

} // namespace jxxc
