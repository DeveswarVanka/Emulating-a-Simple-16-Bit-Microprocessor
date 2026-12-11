
#include "CPU.h"

#include <iostream>
#include <fstream>
#include <stdexcept>
#include <string>

using namespace std;

CPU::CPU()
{
    PC = 0;
}


uint16_t CPU::getOperandValue(const Operand& operand)
{
    switch (operand.type)
    {
        case OperandType::REGISTER:
            return registers.getRegister(operand.registerName);

        case OperandType::IMMEDIATE:
            return operand.value;

        case OperandType::MEMORY:
            return static_cast<uint16_t>(
                memory.readMemory(operand.value)
            );
    }

    throw invalid_argument("Invalid operand type");
}


void CPU::setOperandValue(const Operand& operand, uint16_t value)
{
    switch (operand.type)
    {
        case OperandType::REGISTER:
            registers.setRegister(operand.registerName, value);
            break;

        case OperandType::MEMORY:
            memory.writeMemory(operand.value, value);
            break;

        default:
            throw invalid_argument("Invalid destination");
    }
}


void CPU::loadProgram(const string& filename)
{
    ifstream file(filename);

    if (!file.is_open())
        throw runtime_error("Unable to open instructions.txt");

    string line;
    int lineNumber = 0;

    program.clear();

    while (getline(file, line))
    {
        lineNumber++;

        
        if (line.find_first_not_of(" \t\r\n") == string::npos)
            continue;

        try
        {
            Instruction instruction =
                parser.parseInstruction(line);

            program.push_back(instruction);
        }
        catch (const exception& e)
        {
            throw runtime_error(
                "Error at line " + to_string(lineNumber) +
                ": " + e.what()
            );
        }
    }

    file.close();

    cout << "Program loaded successfully!" << endl;
    cout << "Total instructions: " << program.size() << endl;
}


void CPU::executeInstruction(const Instruction& instruction)
{
    uint16_t operand1;
    uint16_t operand2;
    uint16_t result;

    switch (instruction.opcode)
    {
        case Opcode::MOV:

            operand2 = getOperandValue(instruction.operand2);

            setOperandValue(instruction.operand1, operand2);

            break;

        case Opcode::ADD:

            operand1 = getOperandValue(instruction.operand1);
            operand2 = getOperandValue(instruction.operand2);

            result = alu.execute(
                Operation::ADD, operand1, operand2
            );

            registers.setRegister("AX", result);

            break;

        case Opcode::SUB:

            operand1 = getOperandValue(instruction.operand1);
            operand2 = getOperandValue(instruction.operand2);

            result = alu.execute(
                Operation::SUB, operand1, operand2
            );

            registers.setRegister("AX", result);

            break;

        case Opcode::MUL:

            operand1 = getOperandValue(instruction.operand1);
            operand2 = getOperandValue(instruction.operand2);

            result = alu.execute(
                Operation::MUL, operand1, operand2
            );

            registers.setRegister("AX", result);

            break;

        case Opcode::DIV:

            operand1 = getOperandValue(instruction.operand1);
            operand2 = getOperandValue(instruction.operand2);

            result = alu.execute(
                Operation::DIV, operand1, operand2
            );

            registers.setRegister("AX", result);

            break;

        case Opcode::HLT:

            cout << "\nReceived Interrupt\n";

            cout << "\nSnapshot of the processor\n";

            registers.displayRegisters();

            memory.displayMemory();

            break;
    }
}


void CPU::run()
{
    PC = 0;

    while (PC < program.size())
    {
       
        Instruction instruction = program[PC];

        
        PC++;

        
        if (instruction.opcode == Opcode::HLT)
        {
            executeInstruction(instruction);
            return;
        }

        
        executeInstruction(instruction);
    }

    cout << "Program ended without HLT." << endl;
}
