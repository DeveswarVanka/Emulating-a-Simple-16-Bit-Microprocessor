
#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <cstdint>
using namespace std;

enum class Opcode
{
    MOV,
    ADD,
    SUB,
    MUL,
    DIV,
    HLT
};


enum class OperandType
{
    REGISTER,
    IMMEDIATE,
    MEMORY
};


struct Operand
{
    OperandType type;
    string registerName;
    uint16_t value;
};


struct Instruction
{
    Opcode opcode;
    Operand operand1;
    Operand operand2;
    int operandCount;
};

class Parser
{
public:

    
    Instruction parseInstruction(const string& line);

private:

   
    Operand parseOperand(const string& token);

    
    bool isValidRegister(const string& name);

    
    string toUpperCase(string text);

};

#endif
