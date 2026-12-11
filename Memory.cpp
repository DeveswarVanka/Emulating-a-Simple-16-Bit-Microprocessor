#include"Memory.h"
#include<iostream>
#include<stdexcept>
#include<iomanip>
using namespace std;
Memory::Memory()
{
    for(size_t i=0;i < MEMORY_SIZE;i++)
    {
        memory[i]=0;
    }
}
void Memory::writeMemory(int address,int value)
{
    if(address < 0 || address >= MEMORY_SIZE)
    {
        throw out_of_range("Invalid memory address");
    }
    memory[address]=value;
}
int Memory::readMemory(int address)const
{
    if(address < 0 || address >= MEMORY_SIZE)
    {
        throw out_of_range("Invalid memory address");
    }
    return memory[address];
}
void Memory::displayMemory()const
{
    cout << "\nFirst 16 Memory Contents " << endl;
    for(int i=0;i<16;i++)
    {
        cout << setw(2) << setfill('0') << i << "-->" << memory[i] << endl;
    }

}

