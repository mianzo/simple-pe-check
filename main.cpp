#include <iostream>
#include <fstream>

int main(int argc, char *argv[])
{

    std::string mianzo =
        "\n"
        "  ___________________________\n"
        "   Mianzo PE  ·  PE analyzer\n"
        "  ‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾\n"
        "\n";

    if (argc < 2)
    {
        std::cout << mianzo << "Usage: main.exe <file>\n" << std::endl;
        return 1;
    }

    std::ifstream f(argv[1], std::ios::binary);

    if (!f)
    {
        std::cout << mianzo << "[ERROR] : The file doesn't exist.\n" << std::endl;
        return 1;
    }

    char octets[2];
    f.read(octets, 2);

    f.seekg(60);
    int position;
    f.read((char *)&position, 4);

    char PE[2];
    f.seekg(position);
    f.read(PE, 2);

    unsigned short i386 = 0x014c;
    unsigned short amd64 = 0x8664;
    unsigned short bits;

    f.seekg(position + 4);
    f.read((char*)&bits, 2);

    if (!f)
    {
        std::cout << mianzo << "[ERROR] : Not a PE structure.\n" << std::endl;
        return 1;
    }
    else
    {
        if (PE[0] == 'P' && PE[1] == 'E' && octets[0] == 'M' && octets[1] == 'Z')
        {
            std::cout << mianzo << "[!] : PE (.exe / .dll) detected." << std::endl;

            if (bits == i386)
            {
                std::cout << "[INFO] x32 bits.\n" << std::endl;
            }
            else if (bits == amd64)
            {
                std::cout << "[INFO] x64 bits.\n" << std::endl;
            } else {
                std::cout << "[X] Architecture not found." << std::endl;
            }
        }
        else
        {
            std::cout << mianzo << "[X] : None .exe detected.\n" << std::endl;
        }
    }
}