#include "jxxc/visitor/expression_compiler.hpp"

#include "jxxc/ast/expressions.hpp"

#include "jxxu/bytecode.hpp"
#include "jxxu/bytes_from_x.hpp"

namespace jxxc::visitor {

ExpressionCompiler::ExpressionCompiler(const ConstantPool& constants, const LocalVariables& variables, const LexemePool& lexemes, ErrorFormatter& errfmt)
    : constants{ constants }
    , variables{ variables }
    , lexemes{ lexemes }
    , errfmt{ errfmt } {
}

auto ExpressionCompiler::compile(const ast::Expression& expression, const ConstantPool& constants, const LocalVariables& variables, const LexemePool& lexemes, ErrorFormatter& errfmt) -> std::vector<std::uint8_t> {
    ExpressionCompiler compiler{ constants, variables, lexemes, errfmt };
    compiler.visit(expression);
    return compiler.bytecode;
}

void ExpressionCompiler::visit(const ast::Expression& expr) {
    expr.accept(*this);
}

void ExpressionCompiler::visit(const ast::InvalidExpression& expr) {
    // . . .
}

void ExpressionCompiler::visit(const ast::LiteralExpression& expr) {
    emitByte(jxxu::BytecodeInstruction::LOAD_CONSTANT);
    emit2Bytes(constants.indexOf(expr.literal.lexeme));
}

void ExpressionCompiler::visit(const ast::VariableExpression& expr) {
    if (assignment) {
        variableName = expr.name;
        return;
    }

    emitByte(jxxu::BytecodeInstruction::INT_LOAD);
    emit2Bytes(variables.findVariable(expr.name.lexeme).value().index);
}

void ExpressionCompiler::visit(const ast::BinaryExpression& expr) {
    if (isAssignment(expr.operation.kind)) {
        compileAssignment(expr);
        return;
    }

    expr.leftOperand->accept(*this);
    expr.rightOperand->accept(*this);

    switch (expr.operation.kind) {
        case Token::Kind::PLUS:
            emitByte(jxxu::BytecodeInstruction::INT_ADD);
            break;
        case Token::Kind::MINUS:
            emitByte(jxxu::BytecodeInstruction::INT_SUB);
            break;
        case Token::Kind::STAR:
            emitByte(jxxu::BytecodeInstruction::INT_MUL);
            break;
        case Token::Kind::SLASH:
            emitByte(jxxu::BytecodeInstruction::INT_DIV);
            break;
        case Token::Kind::PERCENT:
            emitByte(jxxu::BytecodeInstruction::INT_MOD);
            break;
        case Token::Kind::LESS_THAN:
            emitByte(jxxu::BytecodeInstruction::INT_LT);
            break;
        case Token::Kind::GREATER_THAN:
            emitByte(jxxu::BytecodeInstruction::INT_GT);
            break;
        case Token::Kind::LESS_THAN_OR_EQUAL:
            emitByte(jxxu::BytecodeInstruction::INT_GT);
            emitByte(jxxu::BytecodeInstruction::INT_NOT);
            break;
        case Token::Kind::GREATER_THAN_OR_EQUAL:
            emitByte(jxxu::BytecodeInstruction::INT_LT);
            emitByte(jxxu::BytecodeInstruction::INT_NOT);
            break;
        case Token::Kind::NOT:
            emitByte(jxxu::BytecodeInstruction::INT_NOT);
            break;
        case Token::Kind::EQUAL:
            emitByte(jxxu::BytecodeInstruction::INT_EQ);
            break;
        case Token::Kind::NOT_EQUAL:
            emitByte(jxxu::BytecodeInstruction::INT_EQ);
            emitByte(jxxu::BytecodeInstruction::INT_NOT);
            break;
        case Token::Kind::AND:
            emitByte(jxxu::BytecodeInstruction::INT_AND);
            break;
        case Token::Kind::OR:
            emitByte(jxxu::BytecodeInstruction::INT_OR);
            break;
        default:
            errfmt.fatal(expr.operation, "unknown kind `{}` of operation to compile", int(expr.operation.kind));
            return;
    }
}

void ExpressionCompiler::visit(const ast::UnaryExpression& expr) {
    expr.operand->accept(*this);

    switch (expr.operation.kind) {
        case Token::Kind::PLUS:
            break;
        case Token::Kind::MINUS:
            emitByte(jxxu::BytecodeInstruction::INT_NEG);
            break;
        default:
            errfmt.fatal(expr.operation, "unknown kind `{}` of operation to compile", int(expr.operation.kind));
            return;
    }
}

void ExpressionCompiler::visit(const ast::VariableDeclaringExpression& expr) {
    expr.initializer->accept(*this);

    emitByte(jxxu::BytecodeInstruction::INT_STORE);
    emit2Bytes(variables.findVariable(expr.name.lexeme).value().index);

    emitByte(jxxu::BytecodeInstruction::INT_LOAD);
    emit2Bytes(variables.findVariable(expr.name.lexeme).value().index);
}

void ExpressionCompiler::emitByte(std::uint8_t byte) {
    bytecode.push_back(byte);
}

void ExpressionCompiler::emit2Bytes(std::uint16_t twoBytes) {
    auto bytes = jxxu::bytesFrom<std::uint16_t>(twoBytes);
    bytecode.insert(bytecode.end(), bytes.begin(), bytes.end());
}

bool ExpressionCompiler::isAssignment(Token::Kind kind) {
    switch (kind) {
        case Token::Kind::ASSIGN:
            return true;
        default:
            return false;
    }
}

void ExpressionCompiler::compileAssignment(const ast::BinaryExpression& expr) {
    assignment = true;
    expr.leftOperand->accept(*this);
    assignment = false;

    Token currentVariableName = variableName;

    expr.rightOperand->accept(*this);

    std::uint16_t index = variables.findVariable(currentVariableName.lexeme).value().index;
    
    emitByte(jxxu::BytecodeInstruction::INT_STORE);
    emit2Bytes(index);
    
    emitByte(jxxu::BytecodeInstruction::INT_LOAD);
    emit2Bytes(index);
}

} // namespace jxxc::visitor
