#pragma once

#include <initializer_list>
#include <map>
#include <memory>

#include "ast/expressions.hpp"
#include "ast/statements.hpp"
#include "constant_pool.hpp"
#include "error_formatter.hpp"
#include "lexeme_pool.hpp"
#include "local_variables.hpp"
#include "scanner.hpp"
#include "source_text.hpp"
#include "tokens.hpp"
#include "type_pool.hpp"

namespace jxxc {

struct ParserContext {
    SourceText& source;
    ErrorFormatter& errfmt;
    LexemePool& lexemes;
    ConstantPool& constants;
    TypePool& types;
    LocalVariables& variables;
};

class Parser {
    using PrefixFunction = auto (Parser::*)() -> ast::Expression*;
    using InfixFunction = auto (Parser::*)(ast::Expression*) -> ast::Expression*;

    struct Precedence {
        enum : int {
            NONE,
            ASSIGNMENT,
            LOGICAL_OR,
            LOGICAL_AND,
            EQUALITY,
            COMPARISON,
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

    ParserContext context;
    Scanner scan;

    Token previousToken;
    Token currentToken;
    Token nextToken;

public:
    explicit Parser(ParserContext);

    auto parse() -> std::unique_ptr<ast::Statement>;
    static auto parse(ParserContext) -> std::unique_ptr<ast::Statement>;

private:
    auto parseEitherExpression() -> ast::Expression*;
    auto parseVariableDeclaringExpression() -> ast::Expression*;
    auto parseExpression(int = Precedence::NONE) -> ast::Expression*;
    auto literal() -> ast::Expression*;
    auto variable() -> ast::Expression*;
    auto unary() -> ast::Expression*;
    auto brackets() -> ast::Expression*;
    auto binary(ast::Expression*) -> ast::Expression*;
    auto assign(ast::Expression*) -> ast::Expression*;

    auto parseStatement() -> ast::Statement*;
    auto parseBlockStatement() -> ast::Statement*;
    auto parseIfStatement() -> ast::Statement*;
    auto parseWhileStatement() -> ast::Statement*;
    auto parseForStatement() -> ast::Statement*;

    auto parseType() -> ast::TypeName*;

    void advance();
    void consume(std::initializer_list<Token::Kind>, const std::string&);
    bool checkCurrent(std::initializer_list<Token::Kind>);
    bool checkNext(std::initializer_list<Token::Kind>);
};

} // namespace jxxc
