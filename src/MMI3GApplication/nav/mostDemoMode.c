/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */

enum { DEMO_FLAG = 8, KEY_OFF = '0', KEY_ON = '1', KEY_TOGGLE = '2' };

extern const char s_demoOff[] __asm__("s_09a20284");
extern const char s_demoOn[] __asm__("s_09a20290");

int hasSystemFlag(int flag) __asm__("FUN_09395230");
int setSystemFlag(int flag) __asm__("FUN_0939525c");
int clearSystemFlag(int flag) __asm__("FUN_09395288");

const char *mostSetDemoMode(int key) __asm__("FUN_093952b4");

const char *mostSetDemoMode(int key)
{
    switch (key) {
    case 0:
        break;
    case KEY_OFF:
        clearSystemFlag(DEMO_FLAG);
        break;
    case KEY_ON:
        setSystemFlag(DEMO_FLAG);
        break;
    case KEY_TOGGLE:
        if (!hasSystemFlag(DEMO_FLAG))
            setSystemFlag(DEMO_FLAG);
        else
            clearSystemFlag(DEMO_FLAG);
        break;
    default:
        return 0;
    }
    if (!hasSystemFlag(DEMO_FLAG))
        return s_demoOff;
    return s_demoOn;
}
