/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int DeviceData_TelType_fromIndex(unsigned int idx, int *out) __asm__("FUN_08089e98");

int DeviceData_TelType_fromIndex(unsigned int idx, int *out)
{
    int ret = 0;

    if (out == 0)
        ret = 1;
    else {
        switch (idx) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
            *out = 0;
            break;
        case 25:
            *out = 4;
            break;
        case 26:
            *out = 2;
            break;
        case 27:
            *out = 0x40;
            break;
        case 28:
            *out = 0x400;
            break;
        case 29:
            *out = 0x80;
            break;
        case 30:
            *out = 0x10;
            break;
        case 31:
            *out = 1;
            break;
        case 32:
            *out = 0x440;
            break;
        case 33:
            *out = 0x41;
            break;
        case 34:
            *out = 0x401;
            break;
        case 35:
            *out = 0x441;
            break;
        case 36:
            *out = 0x81;
            break;
        case 37:
            *out = 0x11;
            break;
        case 38:
            *out = 0x44;
            break;
        case 39:
            *out = 0x404;
            break;
        case 40:
            *out = 0x444;
            break;
        case 41:
            *out = 0x14;
            break;
        case 42:
            *out = 0x84;
            break;
        case 43:
            *out = 5;
            break;
        case 44:
            *out = 0x45;
            break;
        case 45:
            *out = 0x445;
            break;
        case 46:
            *out = 0x405;
            break;
        case 47:
            *out = 0x85;
            break;
        case 48:
            *out = 0x15;
            break;
        case 49:
            *out = 0x42;
            break;
        case 50:
            *out = 0x402;
            break;
        case 51:
            *out = 0x442;
            break;
        case 52:
            *out = 0x82;
            break;
        case 53:
            *out = 0x12;
            break;
        case 54:
            *out = 3;
            break;
        case 55:
            *out = 0x43;
            break;
        case 56:
            *out = 0x403;
            break;
        case 57:
            *out = 0x443;
            break;
        case 58:
            *out = 0x83;
            break;
        case 59:
            *out = 0x13;
            break;
        default:
            *out = 0;
        }
    }
    return ret;
}
