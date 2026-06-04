#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

typedef enum InstructionOpcode
{
    OPCODE_AND,
    OPCODE_OR,
    OPCODE_NOT,
    OPCODE_XOR,
    OPCODE_SHL,
    OPCODE_SHR,
    OPCODE_ADDITION,
    OPCODE_SUBTRACTION
} InstructionOpcode;

typedef struct Instruction
{
    uint16_t opcode : 3;
    uint16_t r0_input : 2;
    uint16_t r1_input : 2;
    uint16_t r0_output : 2;
} Instruction;

typedef struct CPU
{
    uint8_t IP;
    Instruction IR;

    uint8_t R[4];
} CPU;

typedef struct Memory
{
    uint8_t memory[1024];
    int allocated;
} Memory;

typedef struct Program
{
    int32_t offset;
    int32_t data_size;
    int32_t code_size;

    int32_t instructions_count;
    Instruction *instructions;
} Program;

typedef struct VM
{
    CPU cpu;
    Memory memory;
} VM;

typedef bool (*opcode_t)(VM *vm, InstructionOpcode op, uint8_t in0, uint8_t in1, uint8_t *out);

struct OpcodeAction
{
    InstructionOpcode opcode;
    opcode_t function;
};

bool opcode_and(VM *vm, uint8_t in0, uint8_t in1, uint8_t out)
{
    if (vm != NULL)
    {
        vm->cpu.R[out] = vm->cpu.R[in0] & vm->cpu.R[in1];
        return true;
    }
    return false;
}

bool opcode_or(VM *vm, uint8_t in0, uint8_t in1, uint8_t out)
{
    if (vm != NULL)
    {
        vm->cpu.R[out] = vm->cpu.R[in0] | vm->cpu.R[in1];
        return true;
    }
    return false;
}

bool opcode_not(VM *vm, uint8_t in0, uint8_t in1, uint8_t out)
{
    if (vm != NULL)
    {
        vm->cpu.R[out] = ~(vm->cpu.R[out]);
        return true;
    }
    return false;
}

bool opcode_xor(VM *vm, uint8_t in0, uint8_t in1, uint8_t out)
{
    if (vm != NULL)
    {
        vm->cpu.R[out] = vm->cpu.R[in0] ^ vm->cpu.R[in1];
        return true;
    }
    return false;
}

bool opcode_shl(VM *vm, uint8_t in0, uint8_t in1, uint8_t out)
{
    if (vm != NULL)
    {
        vm->cpu.R[out] = vm->cpu.R[in0] << vm->cpu.R[in1];
        return true;
    }
    return false;
}

bool opcode_shr(VM *vm, uint8_t in0, uint8_t in1, uint8_t out)
{
    if (vm != NULL)
    {
        vm->cpu.R[out] = vm->cpu.R[in0] >> vm->cpu.R[in1];
        return true;
    }
    return false;
}

bool opcode_add(VM *vm, uint8_t in0, uint8_t in1, uint8_t out)
{
    if (vm != NULL)
    {
        vm->cpu.R[out] = vm->cpu.R[in0] + vm->cpu.R[in1];
        return true;
    }
    return false;
}

bool opcode_sub(VM *vm, uint8_t in0, uint8_t in1, uint8_t out)
{
    if (vm != NULL)
    {
        vm->cpu.R[out] = vm->cpu.R[in0] - vm->cpu.R[in1];
        return true;
    }
    return false;
}

void print_operation(VM *vm)
{
    Instruction ir = vm->cpu.IR;
    printf("The operation that was executed is: %d\n", ir.opcode);
    printf("The first input was: %d\n", vm->cpu.R[ir.r0_input]);
    printf("The second input was: %d\n", vm->cpu.R[ir.r1_input]);
    printf("The output value is: %d\n\n", vm->cpu.R[ir.r0_output]);
}

bool execute(VM *vm)
{
    Instruction ir = vm->cpu.IR;
    switch (ir.opcode)
    {
    case OPCODE_AND:
        opcode_and(vm, ir.r0_input, ir.r1_input, ir.r0_output);
        print_operation(vm);
        return true;

    case OPCODE_OR:
        opcode_or(vm, ir.r0_input, ir.r1_input, ir.r0_output);
        print_operation(vm);
        return true;

    case OPCODE_NOT:
        opcode_not(vm, ir.r0_input, ir.r1_input, ir.r0_output);
        print_operation(vm);
        return true;

    case OPCODE_XOR:
        opcode_xor(vm, ir.r0_input, ir.r1_input, ir.r0_output);
        print_operation(vm);
        return true;

    case OPCODE_SHL:
        opcode_shl(vm, ir.r0_input, ir.r1_input, ir.r0_output);
        print_operation(vm);
        return true;

    case OPCODE_SHR:
        opcode_shr(vm, ir.r0_input, ir.r1_input, ir.r0_output);
        print_operation(vm);
        return true;

    case OPCODE_ADDITION:
        opcode_add(vm, ir.r0_input, ir.r1_input, ir.r0_output);
        print_operation(vm);
        return true;

    case OPCODE_SUBTRACTION:
        opcode_sub(vm, ir.r0_input, ir.r1_input, ir.r0_output);
        print_operation(vm);
        return true;
    }
    return false;
}

int main()
{
    for (int i = 0; i < 8; i++)
    {

        VM vm = {
            .cpu.R = {5, 6, 3, 4},
            .cpu.IR = {
                .opcode = i,
                .r0_input = 0,
                .r1_input = 1,
                .r0_output = 2}};

        execute(&vm);
    }

    return 0;
}