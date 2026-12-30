#include "jxxc/type_pool.hpp"

#include <algorithm>
#include <format>
#include <map>
#include <stdexcept>

#include "jxxc/lexeme_pool.hpp"

namespace jxxc {

namespace {

auto makePredefinedTypes() -> std::map<TypePool::PredefinedType, std::unique_ptr<ast::TypeName>> {
    // clang-format off
    std::map<TypePool::PredefinedType, std::unique_ptr<ast::TypeName>> types;

    types.insert({
        TypePool::PredefinedType::INT,
        std::make_unique<ast::TypeName>(
            Token{ Token::Kind::INT, LexemePool::PredefinedLexemes::INT, {} }
        )
    });
    // clang-format on

    return types;
}

} // namespace

const std::map<TypePool::PredefinedType, std::unique_ptr<ast::TypeName>> TypePool::PREDEFINED_TYPES{ makePredefinedTypes() };

TypePool::TypePool() {
}

auto TypePool::get(std::size_t name) const -> const ast::TypeName* {
    auto predefined = std::find_if(PREDEFINED_TYPES.begin(), PREDEFINED_TYPES.end(), [name](auto& p) -> bool {
        return p.second->name.lexeme == name;
    });

    if (predefined != PREDEFINED_TYPES.end()) {
        return predefined->second.get();
    }

    auto type = std::find_if(types.begin(), types.end(), [name](auto& p) -> bool {
        return p->name.lexeme == name;
    });

    if (type != types.end()) {
        return *type;
    }

    throw std::runtime_error(std::format("no type `{}` was found", name));
}

auto TypePool::get(PredefinedType type) const -> const ast::TypeName* {
    return PREDEFINED_TYPES.at(type).get();
}

bool TypePool::isType(std::size_t name) const {
    try {
        get(name);
        return true;
    }

    catch (std::runtime_error& e) {
        return false;
    }
}

} // namespace jxxc
