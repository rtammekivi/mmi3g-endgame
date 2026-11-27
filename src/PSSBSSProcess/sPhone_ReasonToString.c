/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
const char *sPhone_ReasonToString(int reason) __asm__("FUN_0812b338");

extern const char reason_unknown[] __asm__("s_08319278");
extern const char reason_1[] __asm__("s_08323d40");
extern const char reason_2[] __asm__("s_08323d60");
extern const char reason_3[] __asm__("s_08323d80");
extern const char reason_4[] __asm__("s_08323da0");
extern const char reason_5[] __asm__("s_08323dc0");
extern const char reason_6[] __asm__("s_08323de0");
extern const char reason_7[] __asm__("s_08323dfc");
extern const char reason_8[] __asm__("s_08323e14");
extern const char reason_9[] __asm__("s_08323e34");
extern const char reason_10[] __asm__("s_08323e54");
extern const char reason_11[] __asm__("s_08323e74");
extern const char reason_12[] __asm__("s_08323e90");
extern const char reason_13[] __asm__("s_08323eac");
extern const char reason_14[] __asm__("s_08323ec8");
extern const char reason_15[] __asm__("s_08323eec");
extern const char reason_16[] __asm__("s_08323f18");
extern const char reason_17[] __asm__("s_08323f3c");
extern const char reason_18[] __asm__("s_08323f68");
extern const char reason_19[] __asm__("s_08323f88");
extern const char reason_20[] __asm__("s_08323fac");
extern const char reason_21[] __asm__("s_08323fd8");
extern const char reason_22[] __asm__("s_08324000");
extern const char reason_23[] __asm__("s_0832401c");
extern const char reason_24[] __asm__("s_08324034");
extern const char reason_25[] __asm__("s_08324050");

const char *sPhone_ReasonToString(int reason)
{
    switch (reason) {
    case 1:
        return reason_1;
    case 2:
        return reason_2;
    case 3:
        return reason_3;
    case 4:
        return reason_4;
    case 5:
        return reason_5;
    case 6:
        return reason_6;
    case 7:
        return reason_7;
    case 8:
        return reason_8;
    case 9:
        return reason_9;
    case 10:
        return reason_10;
    case 11:
        return reason_11;
    case 12:
        return reason_12;
    case 13:
        return reason_13;
    case 14:
        return reason_14;
    case 15:
        return reason_15;
    case 16:
        return reason_16;
    case 17:
        return reason_17;
    case 18:
        return reason_18;
    case 19:
        return reason_19;
    case 20:
        return reason_20;
    case 21:
        return reason_21;
    case 22:
        return reason_22;
    case 23:
        return reason_23;
    case 24:
        return reason_24;
    case 25:
        return reason_25;
    }
    return reason_unknown;
}
