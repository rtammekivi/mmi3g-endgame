/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CRBDiagTable.h"

extern const short *characterTypes __asm__("d_09a610f0");

enum { CharacterDigit = 0x20, CharacterLower = 0x10, CharacterUpper = 2, CharacterHex = 1, CharacterAlpha = 0x212, CharacterAlphaNumeric = 0x232 };

enum {
    TextDigit,
    TextAlphaNumeric,
    TextLowerNumeric,
    TextUpperNumeric,
    TextAlpha,
    TextLower,
    TextUpper,
    TextHex,
    TextLowerHex,
    TextUpperHex
};

static inline int isOfType(int character, int type)
{
    return characterTypes[character] & type;
}

int CRBDiagTable::checkText(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result)
{
    short row = -1;
    unsigned remaining = 0;
    unsigned type = 0;
    if (!values) {
        sendOutput(FunctionDenial, m_factory, execInfo, 0);
        return ResultNone;
    }
    for (short i = 0; i < values->valueCount(); i++) {
        int isWrong = 1;
        if (!remaining) {
            row++;
            if (m_columnCount == 1)
                remaining = 1;
            else {
                getCell(&remaining, 1, row);
                if (!remaining)
                    remaining = 1;
            }
            if (!getCell(&type, 0, row))
                goto denied;
        }
        int character = values->int32(i);
        switch (type) {
        case TextDigit:
            isWrong = !isOfType(character, CharacterDigit);
            break;
        case TextAlphaNumeric:
            isWrong = !isOfType(character, CharacterAlphaNumeric);
            break;
        case TextLowerNumeric:
            if (isOfType(character, CharacterDigit) || (isOfType(character, CharacterAlphaNumeric) && isOfType(character, CharacterLower)))
                isWrong = 0;
            break;
        case TextUpperNumeric:
            if (isOfType(character, CharacterDigit) || (isOfType(character, CharacterAlphaNumeric) && isOfType(character, CharacterUpper)))
                isWrong = 0;
            break;
        case TextAlpha:
            isWrong = !isOfType(character, CharacterAlpha);
            break;
        case TextUpper:
            isWrong = !(isOfType(character, CharacterAlpha) && isOfType(character, CharacterUpper));
            break;
        case TextLower:
            isWrong = !(isOfType(character, CharacterAlpha) && isOfType(character, CharacterLower));
            break;
        case TextHex:
            isWrong = !isOfType(character, CharacterHex);
            break;
        case TextLowerHex:
            if (isOfType(character, CharacterDigit) || (isOfType(character, CharacterHex) && isOfType(character, CharacterLower)))
                isWrong = 0;
            break;
        case TextUpperHex:
            if (isOfType(character, CharacterDigit) || (isOfType(character, CharacterHex) && isOfType(character, CharacterUpper)))
                isWrong = 0;
            break;
        }
        if (isWrong == 1) {
            sendOutput(FunctionDenial, m_factory, execInfo, 0);
            return ResultNone;
        }
        remaining--;
    }
    if (getCell(&type, 0, row + 1) || remaining) {
    denied:
        sendOutput(FunctionDenial, m_factory, execInfo, 0);
        return ResultNone;
    }
    *result = values->clone();
    return ResultOutput;
}
