#pragma once

#include <cstddef>
#include <iosfwd>

namespace jxxc {

struct Position {
    std::size_t line{ 0 };
    std::size_t column{ 0 };
    std::streampos lineStart{};

    Position() = default;

    Position(std::size_t line, std::size_t column, std::streampos lineStart)
        : line{ line }
        , column{ column }
        , lineStart{ lineStart } {
    }
};

struct Token {
    enum class Kind {
        PLACEHOLDER,

        ERROR,
        UNRECOGNIZED,
        INVALID_INT_LITERAL,

        _EOF,

        IDENTIFIER,

        INT_LITERAL,

        PLUS,
        MINUS,
        STAR,
        SLASH,
        PERCENT,

        ASSIGN,

        LESS_THAN,
        GREATER_THAN,
        LESS_THAN_OR_EQUAL,
        GREATER_THAN_OR_EQUAL,
        NOT,
        EQUAL,
        NOT_EQUAL,

        AND,
        OR,

        SEMICOLON,

        L_ROUND,
        R_ROUND,
        L_CURLY,
        R_CURLY,

        INT,

        IF,
        ELSE,

        WHILE,
        FOR,
    };

    Kind kind{ Kind::PLACEHOLDER };
    std::size_t lexeme{ 0 };
    Position position{};

    Token() = default;

    Token(Kind kind, std::size_t lexeme, Position position)
        : kind{ kind }
        , lexeme{ lexeme }
        , position{ position } {
    }
};

} // namespace jxxc
