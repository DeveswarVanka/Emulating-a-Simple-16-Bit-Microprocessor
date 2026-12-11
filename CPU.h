
#ifndef CPU_H
#define CPU_H

#include "Registers.h"
#include "Memory.h"
#include "ALU.h"
#include "Parser.h"

#include <vector>
#include <string>
#include <cstddef>
using namespace std;
class CPU
{
private:

    Registers registers;
    Memory memory;
    ALU alu;
    Parser parser;

    vector<Instruction> program;

    size_t PC;

   
    uint16_t getOperandValue(const Operand& operand);

    
    void setOperandValue(const Operand& operand, uint16_t value);

    
    void executeInstruction(const Instruction& instruction);

public:

    CPU();

    
    void loadProgram(const string& filename);

    
    void run();
};

#endif
