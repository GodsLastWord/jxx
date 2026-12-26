#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace jxxc {

class LexemePool {
    std::vector<std::string> lexemes;

public:
    struct PredefinedLexemes {
        enum : std::size_t {
            EMPTY,
            INT,
        };
    };

    explicit LexemePool() {
        add("");
        add("int");
    }

    std::size_t add(const std::string&);
    auto get(std::size_t) const -> const std::string&;
};

} // namespace jxxc
