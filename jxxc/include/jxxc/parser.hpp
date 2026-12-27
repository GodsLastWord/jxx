#pragma once

#include <initializer_list>
#include <map>
#include <memory>

#include "ast/expressions.hpp"
#include "ast/statements.hpp"
#include "constant_pool.hpp"
#include "error_formatter.hpp"
#include "lexeme_pool.hpp"
#include "scanner.hpp"
#include "source_text.hpp"
#include "tokens.hpp"
#include "type_pool.hpp"

namespace jxxc {

class Parser {
    using PrefixFunction = auto (Parser::*)() -> ast::Expression*;
    using InfixFunction = auto (Parser::*)(ast::Expression*) -> ast::Expression*;

    struct Precedence {
        enum : int {
            NONE,
            ADDITIVE,
            MULTIPLICATIVE,
            UNARY,
        };
    };

    struct ParseRule {
        const int precedence{ Precedence::NONE };
        const PrefixFunction prefix{ nullptr };
        const InfixFunction infix{ nullptr };
    };

    static std::map<Token::Kind, ParseRule> PARSE_RULES;

    ErrorFormatter& errfmt;
    ConstantPool& constants;
    TypePool& types;
    Scanner scan;

    Token previousToken;
    Token currentToken;
    Token nextToken;

public:
    explicit Parser(SourceText&, LexemePool&, ConstantPool&, TypePool&, ErrorFormatter&);

    auto parse() -> std::unique_ptr<ast::Statement>;
    static auto parse(SourceText&, LexemePool&, ConstantPool&, TypePool&, ErrorFormatter&) -> std::unique_ptr<ast::Statement>;

private:
    auto parseEitherExpression() -> ast::Expression*;
    auto parseVariableDeclaringExpression() -> ast::Expression*;
    auto parseExpression(int = Precedence::NONE) -> ast::Expression*;
    auto literal() -> ast::Expression*;
    auto unary() -> ast::Expression*;
    auto brackets() -> ast::Expression*;
    auto binary(ast::Expression*) -> ast::Expression*;

    auto parseStatement() -> ast::Statement*;
    auto parseBlockStatement() -> ast::Statement*;

    auto parseType() -> ast::Type*;

    void advance();
    void consume(std::initializer_list<Token::Kind>, const std::string&);
    bool checkCurrent(std::initializer_list<Token::Kind>);
    bool checkNext(std::initializer_list<Token::Kind>);
};

} // namespace jxxc
