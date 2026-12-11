
#include <iostream>
#include "CPU.h"

using namespace std;

int main()
{
    try
    {
        CPU cpu;
        cpu.loadProgram("instructions.txt");
        cpu.run();
    }
    catch (const exception& e)
    {
        cerr << "Error: " << e.what() << endl;
    }

    return 0;
}
