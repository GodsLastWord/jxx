#include "jxxc/visitor/statement_compiler.hpp"

#include "jxxc/ast/statements.hpp"
#include "jxxc/visitor/expression_compiler.hpp"

namespace jxxc::visitor {

StatementCompiler::StatementCompiler(const ConstantPool& constants, const LexemePool& lexemes, ErrorFormatter& errfmt)
    : constants{ constants }
    , lexemes{ lexemes }
    , errfmt{ errfmt } {
}

auto StatementCompiler::compile(const ast::Statement& stmt, const ConstantPool& constants, const LexemePool& lexemes, ErrorFormatter& errfmt) -> std::vector<std::uint8_t> {
    StatementCompiler compiler{ constants, lexemes, errfmt };
    compiler.visit(stmt);
    return compiler.bytecode;
}

void StatementCompiler::visit(const ast::Statement& stmt) {
    stmt.accept(*this);
}

void StatementCompiler::visit(const ast::InvalidStatement& stmt) {
    // . . .
}

void StatementCompiler::visit(const ast::ExpressionStatement& stmt) {
    bytecode.append_range(ExpressionCompiler::compile(*stmt.expression, constants, lexemes, errfmt));
}

void StatementCompiler::visit(const ast::BlockStatement& stmt) {
    for (ast::Statement* s : stmt.statements) {
        s->accept(*this);
    }
}

} // namespace jxxc::visitor
