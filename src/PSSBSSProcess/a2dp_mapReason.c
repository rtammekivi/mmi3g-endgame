/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
unsigned char a2dp_mapReason(unsigned char reason) __asm__("FUN_081da374");

unsigned char a2dp_mapReason(unsigned char reason)
{
    unsigned char r = 0;

    switch (reason) {
    case 0:
        r = 0;
        break;
    case 1:
        r = 1;
        break;
    case 2:
        r = 2;
        break;
    case 3:
        r = 3;
        break;
    case 4:
        r = 4;
        break;
    case 5:
        r = 5;
        break;
    case 6:
        r = 6;
        break;
    case 7:
        r = 7;
        break;
    case 8:
        r = 8;
        break;
    case 9:
        r = 9;
        break;
    case 10:
        r = 10;
        break;
    case 11:
        r = 11;
        break;
    case 12:
        r = 12;
        break;
    case 13:
        r = 13;
        break;
    case 14:
        r = 14;
        break;
    case 15:
        r = 15;
        break;
    case 16:
        r = 16;
        break;
    case 17:
        r = 17;
        break;
    case 18:
        r = 18;
        break;
    case 19:
        r = 19;
        break;
    case 20:
        r = 20;
        break;
    case 21:
        r = 21;
        break;
    case 22:
        r = 22;
        break;
    case 23:
        r = 23;
        break;
    case 24:
        r = 24;
        break;
    case 25:
        r = 25;
        break;
    case 26:
        r = 26;
        break;
    case 27:
        r = 27;
        break;
    case 28:
        r = 28;
        break;
    case 29:
        r = 29;
        break;
    case 30:
        r = 30;
        break;
    case 31:
        r = 31;
        break;
    case 32:
        r = 32;
        break;
    case 33:
        r = 33;
        break;
    case 34:
        r = 34;
        break;
    case 35:
        r = 35;
        break;
    case 36:
        r = 36;
        break;
    case 37:
        r = 37;
        break;
    case 38:
        r = 38;
        break;
    case 39:
        r = 39;
        break;
    case 40:
        r = 40;
        break;
    case 41:
        r = 41;
        break;
    case 48:
        r = 48;
        break;
    case 49:
        r = 49;
        break;
    case 255:
        r = 255;
        break;
    default:
        r = 0xfe;
        break;
    }
    return r;
}
