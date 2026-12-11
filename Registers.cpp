#include "Registers.h"
#include<iostream>
#include<stdexcept>
using namespace std;
Registers::Registers()
{
    AX=0;
    BX=0;
    CX=0;
    DX=0;
}
uint16_t Registers::getRegister(const string &name)const
{
    if(name=="AX")
    {
        return AX;
    }
    else if(name=="BX")
    {
        return BX;
    }
    else if(name=="CX")
    {
        return CX;
    }
    else if(name=="DX")
    {
        return DX;
    }
    else
    {
        throw invalid_argument("Invalid register name");
    }
}
void Registers::setRegister(const string &name,uint16_t value)
{
    if(name=="AX")
    {
        AX=value;
    }
    else if(name=="BX")
    {
        BX=value;
    }
    else if(name=="CX")
    {
        CX=value;
    }
    else if(name=="DX")
    {
        DX=value;
    }
    else
    {
        throw invalid_argument("Invalid register name");
    }
}
void Registers::displayRegisters()const
{
    cout << "AX:" << AX << endl;
    cout << "BX:" << BX << endl;
    cout << "CX:" << CX << endl;
    cout << "DX:" << DX << endl;
}