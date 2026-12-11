#ifndef MEMORY_H
#define MEMORY_H
#include <cstddef>
class Memory
{
    private:
    static const size_t MEMORY_SIZE = 65536;
    int memory[MEMORY_SIZE];
    public:
    Memory();
    void writeMemory(int address,int value);
    int readMemory(int address)const;
    void displayMemory() const;
};
#endif