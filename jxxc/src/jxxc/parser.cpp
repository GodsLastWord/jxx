#include <initializer_list>

#include "jxxc/ast/expressions.hpp"
#include "jxxc/ast/statements.hpp"
#include "jxxc/local_variables.hpp"
#include "jxxc/parser.hpp"
#include "jxxc/tokens.hpp"
#include "jxxc/visitor/assignment_checker.hpp"

namespace jxxc {

std::map<Token::Kind, Parser::ParseRule> Parser::PARSE_RULES{
    { Token::Kind::INT_LITERAL,           { Precedence::NONE, &Parser::literal, nullptr }           },
    { Token::Kind::IDENTIFIER,            { Precedence::NONE, &Parser::variable, nullptr }          },
    { Token::Kind::PLUS,                  { Precedence::ADDITIVE, &Parser::unary, &Parser::binary } },
    { Token::Kind::MINUS,                 { Precedence::ADDITIVE, &Parser::unary, &Parser::binary } },
    { Token::Kind::STAR,                  { Precedence::MULTIPLICATIVE, nullptr, &Parser::binary }  },
    { Token::Kind::SLASH,                 { Precedence::MULTIPLICATIVE, nullptr, &Parser::binary }  },
    { Token::Kind::PERCENT,               { Precedence::MULTIPLICATIVE, nullptr, &Parser::binary }  },
    { Token::Kind::ASSIGN,                { Precedence::ASSIGNMENT, nullptr, &Parser::assign }      },
    { Token::Kind::LESS_THAN,             { Precedence::COMPARISON, nullptr, &Parser::binary }      },
    { Token::Kind::GREATER_THAN,          { Precedence::COMPARISON, nullptr, &Parser::binary }      },
    { Token::Kind::LESS_THAN_OR_EQUAL,    { Precedence::COMPARISON, nullptr, &Parser::binary }      },
    { Token::Kind::GREATER_THAN_OR_EQUAL, { Precedence::COMPARISON, nullptr, &Parser::binary }      },
    { Token::Kind::NOT,                   { Precedence::UNARY, &Parser::unary, nullptr }            },
    { Token::Kind::EQUAL,                 { Precedence::EQUALITY, nullptr, &Parser::binary }        },
    { Token::Kind::NOT_EQUAL,             { Precedence::EQUALITY, nullptr, &Parser::binary }        },
    { Token::Kind::AND,                   { Precedence::LOGICAL_AND, nullptr, &Parser::binary }     },
    { Token::Kind::OR,                    { Precedence::LOGICAL_OR, nullptr, &Parser::binary }      },
    { Token::Kind::L_ROUND,               { Precedence::NONE, &Parser::brackets, nullptr }          },
};

Parser::Parser(ParserContext context)
    : context{ context }
    , scan{ context.source, context.lexemes, context.errfmt } {

    advance();
    advance();
}

auto Parser::parse(ParserContext context) -> std::unique_ptr<ast::Statement> {
    return Parser{ context }.parse();
}

auto Parser::parse() -> std::unique_ptr<ast::Statement> {
    return std::unique_ptr<ast::Statement>{ parseStatement() };
}

auto Parser::parseEitherExpression() -> ast::Expression* {

    if (context.types.isType(currentToken.lexeme) && checkNext({ Token::Kind::IDENTIFIER })) {
        return parseVariableDeclaringExpression();
    }

    return parseExpression();
}

auto Parser::parseVariableDeclaringExpression() -> ast::Expression* {
    auto type = parseType();

    consume({ Token::Kind::IDENTIFIER }, "a valid identifier");
    Token name = previousToken;

    if (context.variables.hasWithinCurrent(name.lexeme)) {
        context.errfmt.error(name, "this name is already used");
    }

    else {
        context.variables.add(name, type);
    }

    consume({ Token::Kind::ASSIGN }, "`=`");

    return new ast::VariableDeclaringExpression{ type, name, parseExpression() };
}

auto Parser::parseExpression(int precedence) -> ast::Expression* {

    if (!PARSE_RULES.contains(currentToken.kind) || PARSE_RULES[currentToken.kind].prefix == nullptr) {
        context.errfmt.expected(currentToken, "a primary expression");
        advance();
        return new ast::InvalidExpression{ previousToken };
    }

    ast::Expression* expr = (this->*PARSE_RULES[currentToken.kind].prefix)();

    while (true) {

        if (!PARSE_RULES.contains(currentToken.kind))
            break;

        ParseRule rule = PARSE_RULES[currentToken.kind];

        if (rule.infix == nullptr)
            break;

        if (rule.precedence <= precedence)
            break;

        expr = (this->*rule.infix)(expr);
    }

    return expr;
}

auto Parser::literal() -> ast::Expression* {
    switch (currentToken.kind) {
        case Token::Kind::INT_LITERAL:
            context.constants.addInt(currentToken.lexeme);
        default:
            break;
    }

    advance();
    return new ast::LiteralExpression{ previousToken };
}

auto Parser::variable() -> ast::Expression* {
    advance();

    if (!context.variables.has(previousToken.lexeme)) {
        context.errfmt.error(previousToken, "an undeclared name was found");
    }

    return new ast::VariableExpression{ previousToken };
};

auto Parser::unary() -> ast::Expression* {
    advance();
    Token operation = previousToken;
    return new ast::UnaryExpression{ operation, parseExpression(Precedence::UNARY) };
}

auto Parser::brackets() -> ast::Expression* {
    advance();
    ast::Expression* expr = parseExpression();
    consume({ Token::Kind::R_ROUND }, "`)`");
    return expr;
}

auto Parser::binary(ast::Expression* expr) -> ast::Expression* {
    advance();
    Token operation = previousToken;
    int operationPrecedence = PARSE_RULES[operation.kind].precedence;
    return new ast::BinaryExpression{ operation, expr, parseExpression(operationPrecedence) };
}

auto Parser::assign(ast::Expression* expr) -> ast::Expression* {
    advance();
    Token operation = previousToken;
    int operationPrecedence = PARSE_RULES[operation.kind].precedence - 1;
    return new ast::BinaryExpression{ operation, expr, parseExpression(operationPrecedence) };
}

auto Parser::parseStatement() -> ast::Statement* {

    switch (currentToken.kind) {
        case Token::Kind::L_CURLY:
            return parseBlockStatement();
        case Token::Kind::IF:
            return parseIfStatement();
        case Token::Kind::WHILE:
            return parseWhileStatement();
        case Token::Kind::FOR:
            return parseForStatement();
        default:
            break;
    }

    auto expr = parseEitherExpression();
    visitor::AssignmentChecker::checkForCorrectness(*expr, context.errfmt);

    ast::Statement* stmt = new ast::ExpressionStatement{ expr };

    consume({ Token::Kind::SEMICOLON }, "`;`");
    return stmt;
}

auto Parser::parseBlockStatement() -> ast::Statement* {
    consume({ Token::Kind::L_CURLY }, "`{` to begin a block");
    context.variables.beginScope();

    std::vector<ast::Statement*> statements;
    while (!checkCurrent({ Token::Kind::R_CURLY, Token::Kind::_EOF })) {
        statements.push_back(parseStatement());
    }

    context.variables.endScope();
    consume({ Token::Kind::R_CURLY }, "`}`");
    return new ast::BlockStatement{ std::move(statements) };
}

auto Parser::parseIfStatement() -> ast::Statement* {
    advance(); // skip `if`
    context.variables.beginScope();

    consume({ Token::Kind::L_ROUND }, "`(` to begin a condition");
    auto condition = parseEitherExpression();
    consume({ Token::Kind::R_ROUND }, "`)` to end a condition");

    auto thenBody = parseBlockStatement();

    if (!checkCurrent({ Token::Kind::ELSE })) {
        context.variables.endScope();
        return new ast::IfStatement{ condition, thenBody };
    }

    advance(); // skip `else`

    ast::Statement* elseBody;
    if (checkCurrent({ Token::Kind::IF })) {
        elseBody = parseIfStatement();
    }

    else {
        elseBody = parseBlockStatement();
    }

    context.variables.endScope();
    return new ast::IfElseStatement{ condition, thenBody, elseBody };
}

auto Parser::parseWhileStatement() -> ast::Statement* {
    advance(); // skip `while`
    context.variables.beginScope();

    consume({ Token::Kind::L_ROUND }, "`(` to begin a condition");
    auto condition = parseEitherExpression();
    consume({ Token::Kind::R_ROUND }, "`)` to end a condition");

    auto body = parseBlockStatement();

    context.variables.endScope();
    return new ast::WhileStatement{ condition, body };
}

auto Parser::parseForStatement() -> ast::Statement* {
    advance(); // skip `for`
    context.variables.beginScope();

    consume({ Token::Kind::L_ROUND }, "`(` to begin a condition");
    auto initialization = parseEitherExpression();
    consume({ Token::Kind::SEMICOLON }, "`;` to separate conditions");
    auto condition = parseExpression();
    consume({ Token::Kind::SEMICOLON }, "`;` to separate conditions");
    auto iteration = parseExpression();
    consume({ Token::Kind::R_ROUND }, "`)` to end a condition");

    auto body = parseBlockStatement();

    context.variables.endScope();
    return new ast::ForStatement{ initialization, condition, iteration, body };
}

auto Parser::parseType() -> ast::TypeName* {
    if (!context.types.isType(currentToken.lexeme)) {
        context.errfmt.expected(currentToken, "a type");
    }

    advance();
    return new ast::TypeName{ previousToken };
};

void Parser::advance() {
    previousToken = currentToken;
    currentToken = nextToken;
    nextToken = scan.next();
}

void Parser::consume(std::initializer_list<Token::Kind> kinds, const std::string& message) {
    advance();

    bool found = false;
    for (Token::Kind kind : kinds) {
        if (previousToken.kind == kind) {
            found = true;
        }
    }

    if (!found) {
        context.errfmt.expected(previousToken, "{}", message);
    }
}

bool Parser::checkCurrent(std::initializer_list<Token::Kind> kinds) {
    for (Token::Kind kind : kinds) {
        if (currentToken.kind == kind) {
            return true;
        }
    }

    return false;
}

bool Parser::checkNext(std::initializer_list<Token::Kind> kinds) {
    for (Token::Kind kind : kinds) {
        if (nextToken.kind == kind) {
            return true;
        }
    }

    return false;
}

} // namespace jxxc
