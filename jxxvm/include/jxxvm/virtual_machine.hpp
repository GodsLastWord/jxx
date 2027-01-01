#pragma once

#include <cstdint>
#include <map>
#include <stack>

#include "jxxvm/constant_pool.hpp"

namespace jxxvm {

class VirtualMachine;

namespace {

using InstructionFunction = auto (VirtualMachine::*)(std::size_t) -> std::size_t;

} // namespace

class VirtualMachine {
    const std::vector<std::uint8_t>& bytecode;
    const ConstantPool& constants;

    static const std::size_t MAX_STACK_SIZE;
    std::stack<std::int32_t> stack;

    std::vector<std::int32_t> localIntVariables;

    static const std::map<std::uint8_t, InstructionFunction> INSTRUCTIONS;

public:
    explicit VirtualMachine(const std::vector<std::uint8_t>&, const ConstantPool&, std::uint16_t);

    static void run(const std::vector<std::uint8_t>&, const ConstantPool&, std::uint16_t);
    void run();

private:
    std::size_t noInstruction(std::size_t);
    std::size_t loadConstant(std::size_t);
    std::size_t jump(std::size_t);
    std::size_t jumpIfFalse(std::size_t);
    std::size_t intAdd(std::size_t);
    std::size_t intSub(std::size_t);
    std::size_t intMul(std::size_t);
    std::size_t intDiv(std::size_t);
    std::size_t intMod(std::size_t);
    std::size_t intNeg(std::size_t);
    std::size_t intLt(std::size_t);
    std::size_t intGt(std::size_t);
    std::size_t intEq(std::size_t);
    std::size_t intNot(std::size_t);
    std::size_t intAnd(std::size_t);
    std::size_t intOr(std::size_t);
    std::size_t intStore(std::size_t);
    std::size_t intLoad(std::size_t);

    std::int32_t popInt();
    void pushInt(std::int32_t);
};

} // namespace jxxvm
