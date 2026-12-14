/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

extern const char errInternal[] __asm__("s_094e6a7c");
extern const char errRegistrationMissing[] __asm__("s_094e6a8c");
extern const char errRequestImpossible[] __asm__("s_094e6aa4");
extern const char errResourceNotAvailable[] __asm__("s_094e6ab8");
extern const char errAmplifier[] __asm__("s_094e6ad0");
extern const char errParameterNotAvailable[] __asm__("s_094e6ae0");
extern const char errUndefined[] __asm__("s_094e6af8");

const char *errorText(int code) __asm__("FUN_0838c8c0");
const char *errorText(int code)
{
    switch (code) {
    case 0:
        return errInternal;
    case 1:
        return errRegistrationMissing;
    case 2:
        return errRequestImpossible;
    case 3:
        return errResourceNotAvailable;
    case 4:
        return errAmplifier;
    case 7:
        return errParameterNotAvailable;
    default:
        return errUndefined;
    }
}
