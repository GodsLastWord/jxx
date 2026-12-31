#pragma once

#include <map>
#include <string>

#include "jxxc/error_formatter.hpp"
#include "jxxc/lexeme_pool.hpp"
#include "jxxc/source_text.hpp"
#include "tokens.hpp"

namespace jxxc {

class Scanner {

    enum class State {
        ERROR,
        _EOF,
        WHITESPACE,
        WORD,
        NUMBER,
        BRACKET,
        OPERATOR,
        SEPARATOR,
    };

    static const std::map<std::string, Token::Kind> BRACKETS;
    static const std::map<std::string, Token::Kind> OPERATORS;
    static const std::map<std::string, Token::Kind> SEPARATORS;
    static const std::map<std::string, Token::Kind> KEYWORDS;

    SourceText& source;
    LexemePool& lexemes;
    ErrorFormatter& errfmt;

    std::size_t lineCounter{ 1 };
    std::size_t columnCounter{ 1 };
    std::streampos lineStartCounter{};

public:
    explicit Scanner(SourceText&, LexemePool&, ErrorFormatter&);

    Token next();

private:
    auto getState(int) -> State;
    auto currentState(State) -> bool;

    static bool isWhitespace(int);
    static bool isDigit(int);
    static bool isLetter(int);
    static bool isLetterOrDigit(int);
    static bool startsBracket(int);
    static bool startsBracket(const std::string&);
    static bool startsOperator(int);
    static bool startsOperator(const std::string&);
    static bool startsSeparator(int);
    static bool startsSeparator(const std::string&);
    static bool isKeyword(const std::string&);

    static bool isErrorToken(const Token&);

    Token scanEof();
    void skipWhitespace();
    Token scanWord();
    Token scanNumber();
    Token scanBracket();
    Token scanOperator();
    Token scanSeparator();
    Token scanError();

    void handleError(const Token&);

    int peek();
    int advance();
    Position currentPosition();
};

} // namespace jxxc
