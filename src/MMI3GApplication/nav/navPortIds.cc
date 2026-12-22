/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
int getNavPortId(unsigned int port) __asm__("FUN_08ea1dc4");

int getNavPortId(unsigned int port)
{
    switch (port) {
    case 0:
        return 0x200fc;
    case 1:
        return 0x200ff;
    case 2:
        return 0x2065c;
    case 3:
        return 0x20273;
    case 4:
        return 0x2040d;
    case 5:
        return 0x20102;
    case 6:
        return 0x203ad;
    case 7:
        return 0x203ae;
    case 8:
        return 0x20393;
    case 9:
        return 0x200f9;
    case 10:
        return 0x200f8;
    case 11:
        return 0x203a7;
    case 12:
        return 0x203a3;
    case 13:
        return 0x203a4;
    case 14:
        return 0x203a5;
    case 15:
        return 0x203a6;
    case 16:
        return 0x20226;
    case 17:
        return 0x2032d;
    case 18:
        return 0x2066d;
    case 19:
        return 0x2066e;
    case 20:
        return 0x2066b;
    case 21:
        return 0xbd323;
    case 22:
        return 0x20673;
    case 23:
        return 0xbd322;
    case 24:
        return 0x2067f;
    case 25:
        return 0x20680;
    case 26:
        return 0x20681;
    case 27:
        return 0x20682;
    case 28:
        return 0x20683;
    }
    return -1;
}
