#include "jxxc/scanner.hpp"

#include <cctype>
#include <utility>

namespace jxxc {

const std::map<std::string, Token::Kind> Scanner::BRACKETS{
    { "(", Token::Kind::L_ROUND },
    { ")", Token::Kind::R_ROUND },
    { "{", Token::Kind::L_CURLY },
    { "}", Token::Kind::R_CURLY },
};

const std::map<std::string, Token::Kind> Scanner::OPERATORS{
    { "+",  Token::Kind::PLUS                  },
    { "-",  Token::Kind::MINUS                 },
    { "*",  Token::Kind::STAR                  },
    { "/",  Token::Kind::SLASH                 },
    { "%",  Token::Kind::PERCENT               },
    { "=",  Token::Kind::ASSIGN                },
    { "<",  Token::Kind::LESS_THAN             },
    { ">",  Token::Kind::GREATER_THAN          },
    { "<=", Token::Kind::LESS_THAN_OR_EQUAL    },
    { ">=", Token::Kind::GREATER_THAN_OR_EQUAL },
    { "!",  Token::Kind::NOT                   },
    { "==", Token::Kind::EQUAL                 },
    { "!=", Token::Kind::NOT_EQUAL             },
    { "&&", Token::Kind::AND                   },
    { "||", Token::Kind::OR                    },
};

const std::map<std::string, Token::Kind> Scanner::SEPARATORS{
    { ";", Token::Kind::SEMICOLON },
};

const std::map<std::string, Token::Kind> Scanner::KEYWORDS{
    { "and",   Token::Kind::AND   },
    { "or",    Token::Kind::OR    },
    { "int",   Token::Kind::INT   },
    { "if",    Token::Kind::IF    },
    { "else",  Token::Kind::ELSE  },
    { "while", Token::Kind::WHILE },
    { "for",   Token::Kind::FOR   },
};

Scanner::Scanner(SourceText& source, LexemePool& lexemes, ErrorFormatter& errfmt)
    : source{ source }
    , lexemes{ lexemes }
    , errfmt{ errfmt } {
}

Token Scanner::next() {
    Token token;

    switch (getState(peek())) {
        case State::ERROR:
            token = scanError();
            break;
        case State::_EOF:
            token = scanEof();
            break;
        case State::WHITESPACE:
            skipWhitespace();
            return next();
        case State::WORD:
            token = scanWord();
            break;
        case State::NUMBER:
            token = scanNumber();
            break;
        case State::BRACKET:
            token = scanBracket();
            break;
        case State::OPERATOR:
            token = scanOperator();
            break;
        case State::SEPARATOR:
            token = scanSeparator();
            break;
        default:
            std::unreachable();
    }

    if (isErrorToken(token)) {
        handleError(token);
        return next();
    }

    return token;
}

auto Scanner::getState(int c) -> State {

    if (source.eof()) {
        return State::_EOF;
    }

    if (isWhitespace(c)) {
        return State::WHITESPACE;
    }

    if (isLetter(c)) {
        return State::WORD;
    }

    if (isDigit(c)) {
        return State::NUMBER;
    }

    if (startsBracket(c)) {
        return State::BRACKET;
    }

    if (startsOperator(c)) {
        return State::OPERATOR;
    }

    if (startsSeparator(c)) {
        return State::SEPARATOR;
    }

    return State::ERROR;
}

auto Scanner::currentState(State state) -> bool {
    return getState(peek()) == state;
}

bool Scanner::isWhitespace(int c) {
    return std::isspace(c);
}

bool Scanner::isDigit(int c) {
    return '0' <= c && c <= '9';
}

bool Scanner::isLetter(int c) {
    return std::isalpha(c) || c == '_';
}

bool Scanner::isLetterOrDigit(int c) {
    return isLetter(c) || isDigit(c);
}

bool Scanner::startsBracket(int c) {
    // clang-format off
    return std::find_if(BRACKETS.begin(), BRACKETS.end(), [c](auto& p) -> bool {
        return p.first[0] == char(c);
    }) != BRACKETS.end();
    // clang-format on
}

bool Scanner::startsBracket(const std::string& s) {
    // clang-format off
    return std::find_if(BRACKETS.begin(), BRACKETS.end(), [&s](auto& p) -> bool {
        return p.first.starts_with(s);
    }) != BRACKETS.end();
    // clang-format on
}

bool Scanner::startsOperator(int c) {
    // clang-format off
    return std::find_if(OPERATORS.begin(), OPERATORS.end(), [c](auto& p) -> bool {
        return p.first[0] == char(c);
    }) != OPERATORS.end();
    // clang-format on
}

bool Scanner::startsOperator(const std::string& s) {
    // clang-format off
    return std::find_if(OPERATORS.begin(), OPERATORS.end(), [&s](auto& p) -> bool {
        return p.first.starts_with(s);
    }) != OPERATORS.end();
    // clang-format on
}

bool Scanner::startsSeparator(int c) {
    // clang-format off
    return std::find_if(SEPARATORS.begin(), SEPARATORS.end(), [c](auto& p) -> bool {
        return p.first[0] == char(c);
    }) != SEPARATORS.end();
    // clang-format on
}

bool Scanner::startsSeparator(const std::string& s) {
    // clang-format off
    return std::find_if(SEPARATORS.begin(), SEPARATORS.end(), [&s](auto& p) -> bool {
        return p.first.starts_with(s);
    }) != SEPARATORS.end();
    // clang-format on
}

bool Scanner::isKeyword(const std::string& s) {
    return KEYWORDS.contains(s);
}

bool Scanner::isErrorToken(const Token& token) {
    switch (token.kind) {
        case Token::Kind::PLACEHOLDER:
        case Token::Kind::ERROR:
        case Token::Kind::UNRECOGNIZED:
        case Token::Kind::INVALID_INT_LITERAL:
            return true;
        default:
            return false;
    }
}

Token Scanner::scanEof() {
    return { Token::Kind::_EOF, lexemes.add(""), currentPosition() };
}

void Scanner::skipWhitespace() {
    while (isWhitespace(peek())) {
        advance();
    }
}

Token Scanner::scanWord() {
    Position startingPosition = currentPosition();
    std::string lexeme;

    for (int c = peek(); isLetterOrDigit(c); c = advance()) {
        lexeme += char(c);
    }

    Token::Kind kind = isKeyword(lexeme) ? KEYWORDS.at(lexeme) : Token::Kind::IDENTIFIER;

    return { kind, lexemes.add(lexeme), startingPosition };
}

Token Scanner::scanNumber() {
    Position startingPosition = currentPosition();
    std::string lexeme;

    for (int c = peek(); isDigit(c); c = advance()) {
        lexeme += char(c);
    }

    return { Token::Kind::INT_LITERAL, lexemes.add(lexeme), startingPosition };
}

Token Scanner::scanBracket() {
    Position startingPosition = currentPosition();
    std::string lexeme;

    for (int c = peek();; c = advance()) {
        lexeme += char(c);

        if (!startsBracket(lexeme)) {
            lexeme.pop_back();
            break;
        }
    }

    return { BRACKETS.at(lexeme), lexemes.add(lexeme), startingPosition };
}

Token Scanner::scanOperator() {
    Position startingPosition = currentPosition();
    std::string lexeme;

    for (int c = peek();; c = advance()) {
        lexeme += char(c);

        if (!startsOperator(lexeme)) {
            lexeme.pop_back();
            break;
        }
    }

    return { OPERATORS.at(lexeme), lexemes.add(lexeme), startingPosition };
}

Token Scanner::scanSeparator() {
    Position startingPosition = currentPosition();
    std::string lexeme;

    for (int c = peek();; c = advance()) {
        lexeme += char(c);

        if (!startsSeparator(lexeme)) {
            lexeme.pop_back();
            break;
        }
    }

    return { SEPARATORS.at(lexeme), lexemes.add(lexeme), startingPosition };
}

Token Scanner::scanError() {
    Position startingPosition = currentPosition();
    std::string lexeme;

    for (int c = peek(); getState(c) == State::ERROR; c = advance()) {
        lexeme += char(c);
    }

    return { Token::Kind::UNRECOGNIZED, lexemes.add(lexeme), startingPosition };
}

void Scanner::handleError(const Token& error) {
    switch (error.kind) {
        case Token::Kind::ERROR:
            errfmt.error(error, "common error occurred");
            break;
        case Token::Kind::UNRECOGNIZED:
            errfmt.error(error, "unrecognized lexeme was found");
            break;
        case Token::Kind::INVALID_INT_LITERAL:
            errfmt.error(error, "invalid `int` literal format");
            break;
        default:
            errfmt.error(error, "unknown error occurred");
    }
}

int Scanner::peek() {
    return source.peek();
}

int Scanner::advance() {

    int c = source.peek();
    source.advance();

    if (c == '\n') {
        lineCounter++;
        columnCounter = 0;
        lineStartCounter = source.absoluteOffset();
    }
    columnCounter++;

    return source.peek();
}

Position Scanner::currentPosition() {
    return { lineCounter, columnCounter, lineStartCounter };
}

} // namespace jxxc
