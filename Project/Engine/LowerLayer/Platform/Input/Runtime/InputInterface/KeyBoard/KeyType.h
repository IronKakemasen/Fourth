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
            KeyType::kSHIFT
        };

        return allKeyTypes;
    }

    inline KeyType ToKeyType(std::string const& name_)
    {
        static const std::unordered_map<std::string, InputTag::KeyType> table =
        {
            { "kESCAPE", InputTag::KeyType::kESCAPE },
            { "kQ", InputTag::KeyType::kQ },
            { "kW", InputTag::KeyType::kW },
            { "kE", InputTag::KeyType::kE },
            { "kR", InputTag::KeyType::kR },
            { "kT", InputTag::KeyType::kT },
            { "kY", InputTag::KeyType::kY },
            { "kU", InputTag::KeyType::kU },
            { "kI", InputTag::KeyType::kI },
            { "kO", InputTag::KeyType::kO },
            { "kP", InputTag::KeyType::kP },
            { "kA", InputTag::KeyType::kA },
            { "kS", InputTag::KeyType::kS },
            { "kD", InputTag::KeyType::kD },
            { "kF", InputTag::KeyType::kF },
            { "kG", InputTag::KeyType::kG },
            { "kH", InputTag::KeyType::kH },
            { "kJ", InputTag::KeyType::kJ },
            { "kK", InputTag::KeyType::kK },
            { "kL", InputTag::KeyType::kL },
            { "kZ", InputTag::KeyType::kZ },
            { "kX", InputTag::KeyType::kX },
            { "kC", InputTag::KeyType::kC },
            { "kV", InputTag::KeyType::kV },
            { "kB", InputTag::KeyType::kB },
            { "kN", InputTag::KeyType::kN },
            { "kM", InputTag::KeyType::kM },
            { "kUP", InputTag::KeyType::kUP },
            { "kDOWN", InputTag::KeyType::kDOWN },
            { "kLEFT", InputTag::KeyType::kLEFT },
            { "kRIGHT", InputTag::KeyType::kRIGHT },
            { "kSPACE", InputTag::KeyType::kSPACE },
            { "kSHIFT", InputTag::KeyType::kSHIFT },
            { "kNone", InputTag::KeyType::kNone }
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

            KeyNameTable(KeyType::kNone)
        };

        return allNames;
    }
}