#include "jxxc/visitor/statement_compiler.hpp"

#include "jxxc/ast/statements.hpp"
#include "jxxc/visitor/expression_compiler.hpp"

namespace jxxc::visitor {

StatementCompiler::StatementCompiler(const ConstantPool& constants, LocalVariables& variables, const LexemePool& lexemes, ErrorFormatter& errfmt)
    : constants{ constants }
    , variables{ variables }
    , lexemes{ lexemes }
    , errfmt{ errfmt } {
}

auto StatementCompiler::compile(const ast::Statement& stmt, const ConstantPool& constants, LocalVariables& variables, const LexemePool& lexemes, ErrorFormatter& errfmt) -> std::vector<std::uint8_t> {
    StatementCompiler compiler{ constants, variables, lexemes, errfmt };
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
    auto expression = ExpressionCompiler::compile(*stmt.expression, constants, variables, lexemes, errfmt);

    bytecode.insert(bytecode.end(), expression.begin(), expression.end());
}

void StatementCompiler::visit(const ast::BlockStatement& stmt) {
    variables.goDownTo(currentSubscopeIndex);

    std::size_t currentIndex = currentSubscopeIndex;
    currentSubscopeIndex = 0;

    for (ast::Statement* s : stmt.statements) {
        s->accept(*this);
    }
    
    variables.goUp();
    currentSubscopeIndex = currentIndex + 1;
}

} // namespace jxxc::visitor
