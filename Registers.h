#ifndef REGISTERS_H
#define REGISTERS_H
#include<cstdint>
#include<string>
using namespace std;
class Registers
{
    private:
    uint16_t AX;
    uint16_t BX;
    uint16_t CX;
    uint16_t DX;
    public:
    Registers();
    uint16_t getRegister(const string &name)const;
    void setRegister(const string &name,uint16_t value);
    void displayRegisters()const;
};
#endif