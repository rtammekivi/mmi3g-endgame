/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

extern const char cmdMenuRoot[] __asm__("s_09933e14");
extern const char cmdMenuTitle[] __asm__("s_09933e24");
extern const char cmdMenuAudio[] __asm__("s_09933e34");
extern const char cmdMenuAngle[] __asm__("s_09933e44");
extern const char cmdMenuSubtitle[] __asm__("s_09933e54");
extern const char cmdCursorLeft[] __asm__("s_09933e68");
extern const char cmdCursorRight[] __asm__("s_09933e78");
extern const char cmdCursorUp[] __asm__("s_09933e8c");
extern const char cmdCursorDown[] __asm__("s_09933e9c");
extern const char cmdEnter[] __asm__("s_09933eac");
extern const char cmdReturn[] __asm__("s_09933eb8");
extern const char cmdPlay[] __asm__("s_09933ec4");
extern const char cmdPause[] __asm__("s_09933ed0");
extern const char cmdResume[] __asm__("s_09933edc");
extern const char cmdStop[] __asm__("s_09933ee8");
extern const char cmdNext[] __asm__("s_09933ef4");
extern const char cmdPrev[] __asm__("s_09933f00");
extern const char cmdFrameadvance[] __asm__("s_09933f0c");
extern const char cmdFramereverse[] __asm__("s_09933f20");
extern const char cmdTop[] __asm__("s_09933f34");
extern const char cmdGoup[] __asm__("s_09933f3c");
extern const char cmdMenuPtt[] __asm__("s_09933f48");
extern const char cmdRepeatAbOff[] __asm__("s_09933f58");
extern const char cmdRepeatAbPointA[] __asm__("s_09933f6c");
extern const char cmdRepeatAbPointB[] __asm__("s_09933f84");
extern const char cmdRepeatOff[] __asm__("s_09933f9c");
extern const char cmdRepeatChapter[] __asm__("s_09933fac");
extern const char cmdRepeatTitle[] __asm__("s_09933fc0");
extern const char cmdRepeatDisc[] __asm__("s_09933fd4");
extern const char cmdUndefined[] __asm__("s_09933fe4");
extern const char cmdButtonFormat[] __asm__("s_09933fec");

const char *dvdCommandName(unsigned command) __asm__("FUN_08f757c8");

const char *dvdCommandName(unsigned command)
{
    switch (command) {
    case 0:
        return cmdMenuRoot;
    case 1:
        return cmdMenuTitle;
    case 2:
        return cmdMenuAudio;
    case 3:
        return cmdMenuAngle;
    case 4:
        return cmdMenuSubtitle;
    case 5:
        return cmdCursorLeft;
    case 6:
        return cmdCursorRight;
    case 7:
        return cmdCursorUp;
    case 8:
        return cmdCursorDown;
    case 9:
        return cmdEnter;
    case 10:
        return cmdReturn;
    case 11:
        return cmdPlay;
    case 12:
        return cmdPause;
    case 13:
        return cmdResume;
    case 14:
        return cmdStop;
    case 15:
        return cmdNext;
    case 16:
        return cmdPrev;
    case 17:
        return cmdFrameadvance;
    case 18:
        return cmdFramereverse;
    case 19:
        return cmdTop;
    case 20:
        return cmdGoup;
    case 21:
        return cmdMenuPtt;
    case 22:
        return cmdRepeatAbOff;
    case 23:
        return cmdRepeatAbPointA;
    case 24:
        return cmdRepeatAbPointB;
    case 25:
        return cmdRepeatOff;
    case 26:
        return cmdRepeatChapter;
    case 27:
        return cmdRepeatTitle;
    case 28:
        return cmdRepeatDisc;
    }
    unsigned button = command - 29;
    if (button > 99)
        return cmdUndefined;
    CHBString name;
    name.format(cmdButtonFormat, button);
    return name.c_str();
}
