#pragma once

namespace InputTag
{
    enum class KeyType
    {
        kESCAPE = 0x01,
        kQ = 0x10,
        kW = 0x11,
        kE = 0x12,
        kR = 0x13,
        kT = 0x14,
        kY = 0x15,
        kU = 0x16,
        kI = 0x17,
        kO = 0x18,
        kP = 0x19,
        kA = 0x1E,
        kS = 0x1F,
        kD = 0x20,
        kF = 0x21,
        kG = 0x22,
        kH = 0x23,
        kJ = 0x24,
        kK = 0x25,
        kL = 0x26,
        kZ = 0x2C,
        kX = 0x2D,
        kC = 0x2E,
        kV = 0x2F,
        kB = 0x30,
        kN = 0x31,
        kM = 0x32,
        kUP = 0xC8,
        kDOWN = 0xD0,
        kLEFT = 0xCB,
        kRIGHT = 0xCD,
        kSPACE = 0x39,
        kSHIFT = 0x2A
    };

    inline std::vector<std::string> const& WatchAllKeyNames()
    {
        static std::vector<std::string> allNames =
        {
            "ESC",
            "Q", "W", "E", "R", "T", "Y", "U", "I", "O", "P",
            "A", "S", "D", "F", "G", "H", "J", "K", "L",
            "Z", "X", "C", "V", "B", "N", "M",
            "UP", "DOWN", "LEFT", "RIGHT",
            "SPACE", "SHIFT"
        };

        return allNames;
    }


    inline std::string const& KeyNameTable(KeyType type_)
    {
        static std::string table[256]{};
        static int onlyOnce{};

        if (onlyOnce++ == 0)
        {
            table[UINT(KeyType::kESCAPE)] = "ESC";

            table[UINT(KeyType::kQ)] = "Q";
            table[UINT(KeyType::kW)] = "W";
            table[UINT(KeyType::kE)] = "E";
            table[UINT(KeyType::kR)] = "R";
            table[UINT(KeyType::kT)] = "T";
            table[UINT(KeyType::kY)] = "Y";
            table[UINT(KeyType::kU)] = "U";
            table[UINT(KeyType::kI)] = "I";
            table[UINT(KeyType::kO)] = "O";
            table[UINT(KeyType::kP)] = "P";

            table[UINT(KeyType::kA)] = "A";
            table[UINT(KeyType::kS)] = "S";
            table[UINT(KeyType::kD)] = "D";
            table[UINT(KeyType::kF)] = "F";
            table[UINT(KeyType::kG)] = "G";
            table[UINT(KeyType::kH)] = "H";
            table[UINT(KeyType::kJ)] = "J";
            table[UINT(KeyType::kK)] = "K";
            table[UINT(KeyType::kL)] = "L";

            table[UINT(KeyType::kZ)] = "Z";
            table[UINT(KeyType::kX)] = "X";
            table[UINT(KeyType::kC)] = "C";
            table[UINT(KeyType::kV)] = "V";
            table[UINT(KeyType::kB)] = "B";
            table[UINT(KeyType::kN)] = "N";
            table[UINT(KeyType::kM)] = "M";

            table[UINT(KeyType::kUP)] = "UP";
            table[UINT(KeyType::kDOWN)] = "DOWN";
            table[UINT(KeyType::kLEFT)] = "LEFT";
            table[UINT(KeyType::kRIGHT)] = "RIGHT";

            table[UINT(KeyType::kSPACE)] = "SPACE";
            table[UINT(KeyType::kSHIFT)] = "SHIFT";
        }

        return table[UINT(type_)];
    }
}

