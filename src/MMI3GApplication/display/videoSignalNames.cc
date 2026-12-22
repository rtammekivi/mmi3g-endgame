/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
enum { COLOR_NOT_DETECTED = 0, COLOR_DETECTED = 1, COLOR_ERROR = 2 };

const char *signalColorName(const int &color) __asm__("FUN_085e66a8");

extern const char sUndefined[] __asm__("s_095957e0");
extern const char sNoColorDetected[] __asm__("s_09595810");
extern const char sColorDetected[] __asm__("s_09595828");
extern const char sError[] __asm__("s_0959583c");

const char *signalColorName(const int &color)
{
    const char *name = sUndefined;
    switch (color) {
    case COLOR_NOT_DETECTED:
        name = sNoColorDetected;
        break;
    case COLOR_DETECTED:
        name = sColorDetected;
        break;
    case COLOR_ERROR:
        name = sError;
        break;
    }
    return name;
}
