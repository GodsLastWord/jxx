#include "jxxc/visitor/statement_compiler.hpp"

#include "jxxc/ast/statements.hpp"
#include "jxxc/visitor/expression_compiler.hpp"

#include "jxxu/bytecode.hpp"
#include "jxxu/bytes_from_x.hpp"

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
    auto expression = compileExpression(*stmt.expression);

    bytecode.insert(bytecode.end(), expression.begin(), expression.end());
}

void StatementCompiler::visit(const ast::BlockStatement& stmt) {
    std::size_t currentIndex = currentSubscopeIndex;

    if (makeScope) {
        variables.goDownTo(currentSubscopeIndex);
        currentSubscopeIndex = 0;
    }

    for (ast::Statement* s : stmt.statements) {
        s->accept(*this);
    }

    if (makeScope) {
        variables.goUp();
        currentSubscopeIndex = currentIndex + 1;
    }
}

void StatementCompiler::visit(const ast::IfStatement& stmt) {
    std::size_t currentIndex = currentSubscopeIndex;
    variables.goDownTo(currentSubscopeIndex);
    currentSubscopeIndex = 0;

    auto conditionBytecode = compileExpression(*stmt.condition);
    auto bodyBytecode = compileStatement(*stmt.thenBody, false);

    variables.goUp();
    currentSubscopeIndex = currentIndex + 1;

    append(conditionBytecode);

    emitByte(jxxu::BytecodeInstruction::JUMP_IF_FALSE);
    emit2SignedBytes(std::uint16_t(bodyBytecode.size()));

    append(bodyBytecode);
}

void StatementCompiler::visit(const ast::IfElseStatement& stmt) {
    variables.goDownTo(currentSubscopeIndex);

    auto condition = compileExpression(*stmt.condition);
    auto thenBody = compileStatement(*stmt.thenBody, false);

    variables.goUp();
    currentSubscopeIndex += 1;

    append(condition);

    emitByte(jxxu::BytecodeInstruction::JUMP_IF_FALSE);
    // there is `+ 3` becuase we append `JUMP` + index to `elseBody, so `thenBody` becomes 3 bytes longer
    emit2SignedBytes(std::uint16_t(thenBody.size()) + 3);

    append(thenBody);

    variables.goDownTo(currentSubscopeIndex);

    auto elseBody = compileStatement(*stmt.elseBody, false);

    variables.goUp();
    currentSubscopeIndex += 1;

    emitByte(jxxu::BytecodeInstruction::JUMP);
    emit2SignedBytes(std::uint16_t(elseBody.size()));

    append(elseBody);
}

void StatementCompiler::visit(const ast::WhileStatement& stmt) {
    variables.goDownTo(currentSubscopeIndex);

    auto condition = compileExpression(*stmt.condition);
    auto body = compileStatement(*stmt.body, false);

    variables.goUp();
    currentSubscopeIndex += 1;

    append(condition);
    emitByte(jxxu::BytecodeInstruction::JUMP_IF_FALSE);
    // there's `+ 3` because of exactly the same thing as for `IfElseStatement`
    // `body` becomes 3 bytes longer because of `JUMP index` at its end
    // so we need this `JUMP_IF_FALSE` index to jump over body + those 3 bytes
    emit2SignedBytes(std::int16_t(body.size()) + 3);
    append(body);
    emitByte(jxxu::BytecodeInstruction::JUMP);
    // almost the same reason
    // we add `JUMP_IF_FALSE index` at the end of the condition
    // so we can skip the body when the condition is false
    // but to keep looping we need to recalculate the condition again after finishing the body
    // but since we add `JUMP_IF_FALSE index` we need to jump back extra 3 bytes
    emit2SignedBytes(-std::int16_t(condition.size() + 3 + body.size()));
}

auto StatementCompiler::compileExpression(const ast::Expression& expr) -> std::vector<std::uint8_t> {
    return ExpressionCompiler::compile(expr, constants, variables, lexemes, errfmt);
}

auto StatementCompiler::compileStatement(const ast::Statement& stmt, bool makeScope) -> std::vector<std::uint8_t> {
    StatementCompiler compiler{ constants, variables, lexemes, errfmt };
    compiler.makeScope = makeScope;
    compiler.visit(stmt);
    return compiler.bytecode;
}

void StatementCompiler::emitByte(std::uint8_t byte) {
    bytecode.push_back(byte);
}

void StatementCompiler::emit2Bytes(std::uint16_t twoBytes) {
    auto bytes = jxxu::bytesFrom<std::uint16_t>(twoBytes);
    bytecode.insert(bytecode.end(), bytes.begin(), bytes.end());
}

void StatementCompiler::emit2SignedBytes(std::int16_t twoBytes) {
    auto bytes = jxxu::bytesFrom<std::int16_t>(twoBytes);
    bytecode.insert(bytecode.end(), bytes.begin(), bytes.end());
}

void StatementCompiler::append(const std::vector<std::uint8_t>& bytes) {
    bytecode.insert(bytecode.end(), bytes.begin(), bytes.end());
}

} // namespace jxxc::visitor
