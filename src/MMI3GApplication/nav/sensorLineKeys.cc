/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: FUN_08ebab2c=0x08ebab2c */

const char *sensorLineText(int line, int step) __asm__("FUN_08ebab2c");
const char *switchSensorLines(int key) __asm__("FUN_08ebb0f8");

const char *switchSensorLines(int key)
{
    switch (key) {
    case '1':
        return sensorLineText(-1, 1);
    case '2':
        return sensorLineText(-1, -1);
    case '3':
    case 'S':
    case 's':
        return sensorLineText(10, 1);
    case '4':
    case 'G':
    case 'g':
        return sensorLineText(20, 1);
    case '5':
    case 'B':
    case 'b':
        return sensorLineText(30, 1);
    case '6':
        return sensorLineText(40, 1);
    case '7':
        return sensorLineText(50, 1);
    case '8':
        return sensorLineText(60, 1);
    case '9':
        return sensorLineText(70, 1);
    case '0':
        return sensorLineText(80, 1);
    default:
        return sensorLineText(-1, 0);
    }
}
