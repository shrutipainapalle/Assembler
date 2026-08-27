#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        cout << "Usage: ./analyzer opcode.pdf program.asm\n";
        return 1;
    }

    // Convert PDF into text
    string command = "pdftotext -layout " + string(argv[1]) + " opcode.txt";
    system(command.c_str());

    ifstream opcodeFile("opcode.txt");
    ifstream asmFile(argv[2]);

    if (!opcodeFile || !asmFile)
    {
        cout << "Error opening file\n";
        return 1;
    }

    vector<string> opcodes;
    string line, word;

    // Read mnemonics from opcode table
    while (getline(opcodeFile, line))
    {
        stringstream ss(line);
        ss >> word;

        transform(word.begin(), word.end(), word.begin(), ::toupper);

        if (word == "MOV" || word == "ADD" || word == "SUB" ||
            word == "CMP" || word == "JMP" || word == "CALL" ||
            word == "RET" || word == "AND" || word == "MUL" ||
            word == "INC" || word == "DEC")
        {
            opcodes.push_back(word);
        }
    }

    bool mainFound = false;

    // Read assembly program
    while (getline(asmFile, line))
    {
        stringstream ss(line);
        ss >> word;

        if (word == "main:")
        {
            mainFound = true;
            continue;
        }

        if (!mainFound || word.empty() || word[0] == ';')
            continue;

        transform(word.begin(), word.end(), word.begin(), ::toupper);

        // Ignore assembler directives
        if (word == "SECTION" || word == "GLOBAL" ||
            word == "BITS" || word == "DB" || word == "DW" ||
            word == "DD")
            continue;

        bool found = false;

        for (string op : opcodes)
        {
            if (word == op)
            {
                found = true;
                break;
            }
        }

        cout << "Mnemonic: " << word << endl;
        cout << "Exists in opcode table: "
             << (found ? "YES" : "NO") << endl;
    }

    remove("opcode.txt");

    return 0;
}