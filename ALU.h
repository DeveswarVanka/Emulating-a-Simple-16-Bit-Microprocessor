#ifndef ALU_H
#define ALU_H
#include<cstdint>
#include<string>
enum class Operation
{
    ADD,
    SUB,
    MUL,
    DIV
};
class ALU
{
    public:
    uint16_t execute(Operation op,uint16_t operand1,uint16_t operand2);
};
#endif