
#include "Parser.h"

#include <iostream>
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <limits>
using namespace std;

string Parser::toUpperCase(string text)
{
    transform(
        text.begin(),
        text.end(),
        text.begin(),
        [](unsigned char c)
        {
            return static_cast<char>(toupper(c));
        }
    );

    return text;
}

bool Parser::isValidRegister(const std::string& name)
{
    return name == "AX" ||
           name == "BX" ||
           name == "CX" ||
           name == "DX";
}

Operand Parser::parseOperand(const string& token)
{
    Operand operand{};

    
    if (isValidRegister(token))
    {
        operand.type = OperandType::REGISTER;
        operand.registerName = token;

        return operand;
    }

    
    if (token.size() >= 3 &&
        token.front() == '[' &&
        token.back() == ']')
    {
        string address =
            token.substr(1, token.size() - 2);

        if (address.empty() ||
            !all_of(address.begin(), address.end(),
                [](unsigned char c)
                {
                    return isdigit(c);
                }))
        {
            throw invalid_argument(
                "Invalid memory address"
            );
        }

        unsigned long value = stoul(address);

        if (value > 65535)
        {
            throw out_of_range(
                "Memory address out of range"
            );
        }

        operand.type = OperandType::MEMORY;
        operand.value = static_cast<uint16_t>(value);

        return operand;
    }


    if (!token.empty() &&
        std::all_of(token.begin(), token.end(),
            [](unsigned char c)
            {
                return isdigit(c);
            }))
    {
        unsigned long value = stoul(token);

        if (value > 65535)
        {
            throw out_of_range(
                "Immediate value out of range"
            );
        }

        operand.type = OperandType::IMMEDIATE;
        operand.value = static_cast<uint16_t>(value);

        return operand;
    }

    throw invalid_argument("Invalid operand: " + token);
}

Instruction Parser::parseInstruction(const string& line)
{
    Instruction instruction{};


    string text = toUpperCase(line);

    
    auto trim = [](string& str)
    {
        size_t first = str.find_first_not_of(" \t\r\n");

        if (first == string::npos)
        {
            str.clear();
            return;
        }

        size_t last = str.find_last_not_of(" \t\r\n");

        str = str.substr(first, last - first + 1);
    };

    trim(text);

    if (text.empty())
    {
        throw invalid_argument("Empty instruction");
    }

    
    size_t space = text.find_first_of(" \t");

    string opcodeText;
    string operandText;

    if (space == string::npos)
    {
        opcodeText = text;
        operandText = "";
    }
    else
    {
        opcodeText = text.substr(0, space);
        operandText = text.substr(space + 1);

        trim(operandText);
    }

    
    if (opcodeText == "MOV")
        instruction.opcode = Opcode::MOV;

    else if (opcodeText == "ADD")
        instruction.opcode = Opcode::ADD;

    else if (opcodeText == "SUB")
        instruction.opcode = Opcode::SUB;

    else if (opcodeText == "MUL")
        instruction.opcode = Opcode::MUL;

    else if (opcodeText == "DIV")
        instruction.opcode = Opcode::DIV;

    else if (opcodeText == "HLT")
        instruction.opcode = Opcode::HLT;

    else
        throw invalid_argument("Invalid opcode");

    
    if (instruction.opcode == Opcode::HLT)
    {
        if (!operandText.empty())
        {
            throw invalid_argument(
                "HLT does not accept operands"
            );
        }

        instruction.operandCount = 0;
        return instruction;
    }

    
    size_t comma = operandText.find(',');

    if (comma == string::npos ||
        operandText.find(',', comma + 1) != string::npos)
    {
        throw invalid_argument(
            "Instruction must have two operands separated by one comma"
        );
    }

    string firstOperand =
        operandText.substr(0, comma);

    string secondOperand =
        operandText.substr(comma + 1);

    trim(firstOperand);
    trim(secondOperand);

    if (firstOperand.empty() || secondOperand.empty())
    {
        throw invalid_argument("Missing operand");
    }

    
    instruction.operand1 = parseOperand(firstOperand);
    instruction.operand2 = parseOperand(secondOperand);

    
    if (instruction.opcode == Opcode::MOV &&
        instruction.operand1.type == OperandType::IMMEDIATE)
    {
        throw invalid_argument(
            "MOV destination cannot be immediate"
        );
    }

    instruction.operandCount = 2;

    return instruction;
}
