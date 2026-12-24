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
        kSHIFT = 0x2A,
        kCTRL = 0x1D,

        kNone = 0xffff
    };

    inline std::vector<KeyType> const& WatchAllKeyTypes()
    {
        static std::vector<KeyType> allKeyTypes =
        {
            KeyType::kESCAPE,

            KeyType::kQ, KeyType::kW, KeyType::kE, KeyType::kR,
            KeyType::kT, KeyType::kY, KeyType::kU, KeyType::kI,
            KeyType::kO, KeyType::kP,

            KeyType::kA, KeyType::kS, KeyType::kD, KeyType::kF,
            KeyType::kG, KeyType::kH, KeyType::kJ, KeyType::kK,
            KeyType::kL,

            KeyType::kZ, KeyType::kX, KeyType::kC, KeyType::kV,
            KeyType::kB, KeyType::kN, KeyType::kM,

            KeyType::kUP,
            KeyType::kDOWN,
            KeyType::kLEFT,
            KeyType::kRIGHT,

            KeyType::kSPACE,
            KeyType::kSHIFT,
            KeyType::kCTRL
        };

        return allKeyTypes;
    }

    inline KeyType ToKeyType(std::string const& name_)
    {
        static const std::unordered_map<std::string, InputTag::KeyType> table =
        {
            { "ESCAPE", InputTag::KeyType::kESCAPE },
            { "Q", InputTag::KeyType::kQ },
            { "W", InputTag::KeyType::kW },
            { "E", InputTag::KeyType::kE },
            { "R", InputTag::KeyType::kR },
            { "T", InputTag::KeyType::kT },
            { "Y", InputTag::KeyType::kY },
            { "U", InputTag::KeyType::kU },
            { "I", InputTag::KeyType::kI },
            { "O", InputTag::KeyType::kO },
            { "P", InputTag::KeyType::kP },
            { "A", InputTag::KeyType::kA },
            { "S", InputTag::KeyType::kS },
            { "D", InputTag::KeyType::kD },
            { "F", InputTag::KeyType::kF },
            { "G", InputTag::KeyType::kG },
            { "H", InputTag::KeyType::kH },
            { "J", InputTag::KeyType::kJ },
            { "K", InputTag::KeyType::kK },
            { "L", InputTag::KeyType::kL },
            { "Z", InputTag::KeyType::kZ },
            { "X", InputTag::KeyType::kX },
            { "C", InputTag::KeyType::kC },
            { "V", InputTag::KeyType::kV },
            { "B", InputTag::KeyType::kB },
            { "N", InputTag::KeyType::kN },
            { "M", InputTag::KeyType::kM },
            { "UP", InputTag::KeyType::kUP },
            { "DOWN", InputTag::KeyType::kDOWN },
            { "LEFT", InputTag::KeyType::kLEFT },
            { "RIGHT", InputTag::KeyType::kRIGHT },
            { "SPACE", InputTag::KeyType::kSPACE },
            { "SHIFT", InputTag::KeyType::kSHIFT },
            { "Ctrl", InputTag::KeyType::kCTRL },
            { "None", InputTag::KeyType::kNone }
        };

        auto it = table.find(name_);
        ErrorMessageOutput::Assert::DetectError
        (
            it != table.end(),
            name_ + "は対応してない",
            "KeyType.h"
        );

        return it->second;
    }

    inline std::string const& KeyNameTable(KeyType type_)
    {
        static std::unordered_map<KeyType, std::string> table =
        {
            {KeyType::kESCAPE, "ESC"},

            {KeyType::kQ, "Q"},
            {KeyType::kW, "W"},
            {KeyType::kE, "E"},
            {KeyType::kR, "R"},
            {KeyType::kT, "T"},
            {KeyType::kY, "Y"},
            {KeyType::kU, "U"},
            {KeyType::kI, "I"},
            {KeyType::kO, "O"},
            {KeyType::kP, "P"},

            {KeyType::kA, "A"},
            {KeyType::kS, "S"},
            {KeyType::kD, "D"},
            {KeyType::kF, "F"},
            {KeyType::kG, "G"},
            {KeyType::kH, "H"},
            {KeyType::kJ, "J"},
            {KeyType::kK, "K"},
            {KeyType::kL, "L"},

            {KeyType::kZ, "Z"},
            {KeyType::kX, "X"},
            {KeyType::kC, "C"},
            {KeyType::kV, "V"},
            {KeyType::kB, "B"},
            {KeyType::kN, "N"},
            {KeyType::kM, "M"},

            {KeyType::kUP, "UP"},
            {KeyType::kDOWN, "DOWN"},
            {KeyType::kLEFT, "LEFT"},
            {KeyType::kRIGHT, "RIGHT"},

            {KeyType::kSPACE, "SPACE"},
            {KeyType::kSHIFT, "SHIFT"},
            { KeyType::kCTRL, "Ctrl" },
            {KeyType::kNone, "None"}
        };

        return table[type_];
    }

    inline std::vector<std::string> const& WatchAllKeyNames()
    {
        static std::vector<std::string> allNames =
        {
            KeyNameTable(KeyType::kESCAPE),

            KeyNameTable(KeyType::kQ),
            KeyNameTable(KeyType::kW),
            KeyNameTable(KeyType::kE),
            KeyNameTable(KeyType::kR),
            KeyNameTable(KeyType::kT),
            KeyNameTable(KeyType::kY),
            KeyNameTable(KeyType::kU),
            KeyNameTable(KeyType::kI),
            KeyNameTable(KeyType::kO),
            KeyNameTable(KeyType::kP),

            KeyNameTable(KeyType::kA),
            KeyNameTable(KeyType::kS),
            KeyNameTable(KeyType::kD),
            KeyNameTable(KeyType::kF),
            KeyNameTable(KeyType::kG),
            KeyNameTable(KeyType::kH),
            KeyNameTable(KeyType::kJ),
            KeyNameTable(KeyType::kK),
            KeyNameTable(KeyType::kL),

            KeyNameTable(KeyType::kZ),
            KeyNameTable(KeyType::kX),
            KeyNameTable(KeyType::kC),
            KeyNameTable(KeyType::kV),
            KeyNameTable(KeyType::kB),
            KeyNameTable(KeyType::kN),
            KeyNameTable(KeyType::kM),

            KeyNameTable(KeyType::kUP),
            KeyNameTable(KeyType::kDOWN),
            KeyNameTable(KeyType::kLEFT),
            KeyNameTable(KeyType::kRIGHT),

            KeyNameTable(KeyType::kSPACE),
            KeyNameTable(KeyType::kSHIFT),
            KeyNameTable(KeyType::kCTRL),

            KeyNameTable(KeyType::kNone)
        };

        return allNames;
    }
}