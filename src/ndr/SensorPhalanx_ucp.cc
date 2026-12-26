/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops -fweb */
#include <stdio.h>
#include <stdlib.h>

class CSensorPhalanxUcp {
public:
    const char *UcpMode(const char *arg, int n) __asm__("FUN_08071934");
    char m0[0xd26];
    short mUcpMode;
    char md28[0xfd2 - 0xd28];
    char mText[80];
};

const char *CSensorPhalanxUcp::UcpMode(const char *arg, int n)
{
    if (arg != 0) {
        mUcpMode = atoi(arg + 3);
        if (mUcpMode < 0)
            mUcpMode = 0;
        else if (mUcpMode > 2)
            mUcpMode = 2;
    }
    switch (mUcpMode) {
    case 0:
        snprintf(mText, 80, "Normal GPS usage");
        break;
    case 1:
        snprintf(mText, 80, "Ignore GPS");
        break;
    case 2:
        snprintf(mText, 80, "Ignore GPS but use if needed");
        break;
    default:
        snprintf(mText, 80, "Illegal Value");
        break;
    }
    return mText;
}
