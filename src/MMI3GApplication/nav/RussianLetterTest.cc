/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-regmove */
#include "navRussianSpeech.h"

extern const char platformMostdevCollectNavsubsystemSrcNavlibsUtilTstaticstringHpp[] __asm__("s_09468fb8");

bool isLetterAt(const char *text, unsigned int index) __asm__("FUN_082ceafc");

bool isLetterAt(const char *text, unsigned int index)
{
    if (index >= textLength(text))
        assertFailed(0, platformMostdevCollectNavsubsystemSrcNavlibsUtilTstaticstringHpp, 484);
    char letter = text[index];
    return (letter >= 'A' && letter <= 'Z') || (letter >= 'a' && letter <= 'z');
}
