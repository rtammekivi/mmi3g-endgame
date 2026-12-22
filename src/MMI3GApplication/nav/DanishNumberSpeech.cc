/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navNumberSpeech.h"

extern const char *const s_danishDigits[] __asm__("d_09479cfc");
extern const char *const s_danishFinalDigits[] __asm__("d_09479cd4");
extern const char *const s_danishTeens[] __asm__("d_09479d24");
extern const char *const s_danishFinalTeens[] __asm__("d_09479d4c");
extern const char *const s_danishJoinedOnes[] __asm__("d_09479d74");

extern const char hundredep[] __asm__("s_094798f0");
extern const char hundrede[] __asm__("s_094798fc");
extern const char tyve[] __asm__("s_09479908");
extern const char tyvep[] __asm__("s_09479910");
extern const char tredive[] __asm__("s_09479918");
extern const char tredivep[] __asm__("s_09479920");
extern const char fyrre[] __asm__("s_0947992c");
extern const char fyrrep[] __asm__("s_09479934");
extern const char halvTreds[] __asm__("s_0947993c");
extern const char halvTredsp[] __asm__("s_09479948");
extern const char treds[] __asm__("s_09479958");
extern const char tredsp[] __asm__("s_09479960");
extern const char halvFjerds[] __asm__("s_09479968");
extern const char halvFjerdsp[] __asm__("s_09479978");
extern const char firs[] __asm__("s_09479988");
extern const char firsp[] __asm__("s_09479990");
extern const char halvFems[] __asm__("s_09479998");
extern const char halvFemsp[] __asm__("s_094799a4");

int appendDanishNumber(CSpeechText *text, int isFinal, int value) __asm__("FUN_082e3ee0");

int appendDanishNumber(CSpeechText *text, int isFinal, int value)
{
    int hundreds = value / 100 % 10;
    int tens = value / 10 % 10;
    int ones = value % 10;
    const char *words;
    const char *finalWords;
    if (hundreds != 0) {
        appendText(text, s_danishDigits[hundreds]);
        if ((tens == 0 && ones == 0 && isFinal) != 0)
            appendText(text, hundredep);
        else
            appendText(text, hundrede);
    }
    switch (tens) {
    case 1:
        appendText(text, isFinal ? s_danishFinalTeens[ones] : s_danishTeens[ones]);
        return 1;
    case 2:
        words = tyve;
        finalWords = tyvep;
        goto compose;
    case 3:
        words = tredive;
        finalWords = tredivep;
        goto compose;
    case 4:
        words = fyrre;
        finalWords = fyrrep;
        goto compose;
    case 5:
        words = halvTreds;
        finalWords = halvTredsp;
        goto compose;
    case 6:
        words = treds;
        finalWords = tredsp;
        goto compose;
    case 7:
        words = halvFjerds;
        finalWords = halvFjerdsp;
        goto compose;
    case 8:
        words = firs;
        finalWords = firsp;
        goto compose;
    case 9:
        words = halvFems;
        finalWords = halvFemsp;
    compose:
        appendText(text, s_danishJoinedOnes[ones]);
        if ((finalWords && isFinal) != 0)
            appendText(text, finalWords);
        else
            appendText(text, words);
        return 1;
    }
    if ((ones == 0 && value != 0) == 0) {
        words = isFinal ? s_danishFinalDigits[ones] : s_danishDigits[ones];
        appendText(text, words);
    }
    return 1;
}
