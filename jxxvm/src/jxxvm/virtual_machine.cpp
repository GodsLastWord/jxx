#include "jxxvm/virtual_machine.hpp"

#include <print>
#include <stdexcept>

#include "jxxu/bytecode.hpp"
#include "jxxu/bytes_to_x.hpp"

namespace jxxvm {

namespace {

using InstructionFunction = auto (VirtualMachine::*)(std::size_t) -> std::size_t;
using BI = jxxu::BytecodeInstruction;

} // namespace

const std::size_t VirtualMachine::MAX_STACK_SIZE{ 1024 };

const std::map<std::uint8_t, InstructionFunction> VirtualMachine::INSTRUCTIONS{
    { BI::NO_INSTRUCTION, &VirtualMachine::noInstruction },
    { BI::LOAD_CONSTANT,  &VirtualMachine::loadConstant  },
    { BI::JUMP,           &VirtualMachine::jump          },
    { BI::JUMP_IF_FALSE,  &VirtualMachine::jumpIfFalse   },
    { BI::INT_ADD,        &VirtualMachine::intAdd        },
    { BI::INT_SUB,        &VirtualMachine::intSub        },
    { BI::INT_MUL,        &VirtualMachine::intMul        },
    { BI::INT_DIV,        &VirtualMachine::intDiv        },
    { BI::INT_MOD,        &VirtualMachine::intMod        },
    { BI::INT_NEG,        &VirtualMachine::intNeg        },
    { BI::INT_LT,         &VirtualMachine::intLt         },
    { BI::INT_GT,         &VirtualMachine::intGt         },
    { BI::INT_EQ,         &VirtualMachine::intEq         },
    { BI::INT_NOT,        &VirtualMachine::intNot        },
    { BI::INT_AND,        &VirtualMachine::intAnd        },
    { BI::INT_OR,         &VirtualMachine::intOr         },
    { BI::INT_STORE,      &VirtualMachine::intStore      },
    { BI::INT_LOAD,       &VirtualMachine::intLoad       },
};

VirtualMachine::VirtualMachine(const std::vector<std::uint8_t>& bytecode, const ConstantPool& constants, std::uint16_t intVariableCount)
    : bytecode{ bytecode }
    , constants{ constants } {

    localIntVariables.resize(intVariableCount);
}

void VirtualMachine::run(const std::vector<std::uint8_t>& bytecode, const ConstantPool& constants, std::uint16_t intVariableCount) {
    VirtualMachine{ bytecode, constants, intVariableCount }.run();
}

void VirtualMachine::run() {

    for (std::size_t i = 0; i < bytecode.size();) {
        i = (this->*INSTRUCTIONS.at(bytecode[i]))(i);
    }

    for (std::size_t i = 0; i < localIntVariables.size(); i++) {
        std::println("variable {:>5} = {}", i, localIntVariables[i]);
    }
}

std::size_t VirtualMachine::noInstruction(std::size_t i) {
    return i + 1;
}

std::size_t VirtualMachine::loadConstant(std::size_t i) {
    // clang-format off
    const std::uint16_t index = jxxu::bytesTo<std::uint16_t>({
        bytecode[i + 1],
        bytecode[i + 2]
    });
    // clang-format on

    const auto& constant = constants.get(index);
    switch (constant.type) {
        case jxxu::ConstantType::NO_CONSTANT:
            break;
        case jxxu::ConstantType::INT:
            pushInt(constant.intValue);
            break;
    }

    return i + 3;
}

std::size_t VirtualMachine::jump(std::size_t i) {
    return i + 3 + jxxu::bytesTo<std::int16_t>({ bytecode[i + 1], bytecode[i + 2] });
}

std::size_t VirtualMachine::jumpIfFalse(std::size_t i) {
    std::int32_t condition = popInt();

    if (!condition) {
        return i + 3 + jxxu::bytesTo<std::int16_t>({ bytecode[i + 1], bytecode[i + 2] });
    }

    return i + 3;
}

std::size_t VirtualMachine::intAdd(std::size_t i) {
    std::int32_t b = popInt();
    std::int32_t a = popInt();

    pushInt(a + b);
    return i + 1;
}

std::size_t VirtualMachine::intSub(std::size_t i) {
    std::int32_t b = popInt();
    std::int32_t a = popInt();

    pushInt(a - b);
    return i + 1;
}

std::size_t VirtualMachine::intMul(std::size_t i) {
    std::int32_t b = popInt();
    std::int32_t a = popInt();

    pushInt(a * b);
    return i + 1;
}

std::size_t VirtualMachine::intDiv(std::size_t i) {
    std::int32_t b = popInt();
    std::int32_t a = popInt();

    pushInt(a / b);
    return i + 1;
}

std::size_t VirtualMachine::intMod(std::size_t i) {
    std::int32_t b = popInt();
    std::int32_t a = popInt();

    pushInt(a % b);
    return i + 1;
}

std::size_t VirtualMachine::intNeg(std::size_t i) {
    pushInt(-popInt());
    return i + 1;
}

std::size_t VirtualMachine::intLt(std::size_t i) {
    std::int32_t b = popInt();
    std::int32_t a = popInt();

    pushInt(a < b);
    return i + 1;
}

std::size_t VirtualMachine::intGt(std::size_t i) {
    std::int32_t b = popInt();
    std::int32_t a = popInt();

    pushInt(a > b);
    return i + 1;
}

std::size_t VirtualMachine::intEq(std::size_t i) {
    std::int32_t b = popInt();
    std::int32_t a = popInt();

    pushInt(a == b);
    return i + 1;
}

std::size_t VirtualMachine::intNot(std::size_t i) {
    std::int32_t a = popInt();

    pushInt(!a);
    return i + 1;
}

std::size_t VirtualMachine::intAnd(std::size_t i) {
    std::int32_t b = popInt();
    std::int32_t a = popInt();

    pushInt(a && b);
    return i + 1;
}

std::size_t VirtualMachine::intOr(std::size_t i) {
    std::int32_t b = popInt();
    std::int32_t a = popInt();

    pushInt(a || b);
    return i + 1;
}

std::size_t VirtualMachine::intStore(std::size_t i) {
    // clang-format off
    const std::uint16_t index = jxxu::bytesTo<std::uint16_t>({
        bytecode[i + 1],
        bytecode[i + 2]
    });
    // clang-format on

    localIntVariables[index] = popInt();
    return i + 3;
}

std::size_t VirtualMachine::intLoad(std::size_t i) {
    // clang-format off
    const std::uint16_t index = jxxu::bytesTo<std::uint16_t>({
        bytecode[i + 1],
        bytecode[i + 2]
    });
    // clang-format on

    pushInt(localIntVariables[index]);
    return i + 3;
}

std::int32_t VirtualMachine::popInt() {
    if (stack.empty()) {
        throw std::runtime_error("error: stack underflow");
    }

    std::int32_t value = stack.top();
    stack.pop();
    return value;
}

void VirtualMachine::pushInt(std::int32_t value) {
    if (stack.size() >= MAX_STACK_SIZE) {
        throw std::runtime_error("error: stack overflow");
    }

    stack.push(value);
}

} // namespace jxxvm
