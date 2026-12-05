#include "jxxvm/virtual_machine.hpp"

#include <stdexcept>
#include <print>

#include "jxxu/bytecode.hpp"
#include "jxxu/bytes_from_x.hpp"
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
    { BI::INT_ADD,        &VirtualMachine::intAdd        },
    { BI::INT_SUB,        &VirtualMachine::intSub        },
    { BI::INT_MUL,        &VirtualMachine::intMul        },
    { BI::INT_DIV,        &VirtualMachine::intDiv        },
    { BI::INT_NEG,        &VirtualMachine::intNeg        },
};

VirtualMachine::VirtualMachine(const std::vector<std::uint8_t>& bytecode, const ConstantPool& constants)
    : bytecode{ bytecode }
    , constants{ constants } {
}

void VirtualMachine::run(const std::vector<std::uint8_t>& bytecode, const ConstantPool& constants) {
    VirtualMachine{ bytecode, constants }.run();
}

void VirtualMachine::run() {

    for (std::size_t i = 0; i < bytecode.size();) {
        i += (this->*INSTRUCTIONS.at(bytecode[i]))(i);
    }

    while (!stack.empty()) {
        std::println("result: {}", popInt());
    }
}

std::size_t VirtualMachine::noInstruction(std::size_t i) {
    return 1;
}

std::size_t VirtualMachine::loadConstant(std::size_t i) {
    // clang-format off
    const std::uint16_t constantIndex = jxxu::bytesTo<std::uint16_t>({
        bytecode[i + 1],
        bytecode[i + 2]
    });
    // clang-format on

    const auto& constant = constants.get(constantIndex);
    switch (constant.type) {
        case jxxu::ConstantType::NO_CONSTANT:
            break;
        case jxxu::ConstantType::INT:
            pushInt(constant.intValue);
            break;
    }

    return 3;
}

std::size_t VirtualMachine::intAdd(std::size_t i) {
    std::int32_t b = popInt();
    std::int32_t a = popInt();
    
    pushInt(a + b);
    return 1;
}

std::size_t VirtualMachine::intSub(std::size_t i) {
    std::int32_t b = popInt();
    std::int32_t a = popInt();
    
    pushInt(a - b);
    return 1;
}

std::size_t VirtualMachine::intMul(std::size_t i) {
    std::int32_t b = popInt();
    std::int32_t a = popInt();
    
    pushInt(a * b);
    return 1;
}

std::size_t VirtualMachine::intDiv(std::size_t i) {
    std::int32_t b = popInt();
    std::int32_t a = popInt();
    
    pushInt(a / b);
    return 1;
}

std::size_t VirtualMachine::intNeg(std::size_t i) {
    pushInt(-popInt());
    return 1;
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
