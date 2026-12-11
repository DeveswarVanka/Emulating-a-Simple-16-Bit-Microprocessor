#include "ALU.h"
#include<stdexcept>
using namespace std;
uint16_t ALU::execute(Operation op,uint16_t operand1,uint16_t operand2)
{
    switch(op)
    {
        case Operation::ADD:
        {
            uint32_t result=static_cast<uint32_t>(operand1)+operand2;
            return static_cast<uint16_t>(result);
        }
        case Operation::SUB:
        {
            return static_cast<uint16_t>(operand1-operand2);
        }
        case Operation::MUL:
        {
            uint32_t result=static_cast<uint32_t>(operand1)*operand2;
            return static_cast<uint32_t>(result);
        }
        case Operation::DIV:
        {
            if(operand2==0)
            {
                throw runtime_error("Division by zero error");
            }
            return operand1/operand2;
        }
        default:
        {
            throw invalid_argument("Invalid ALU operation");
        }
    }
}