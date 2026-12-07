/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");
extern char o09cf5e04[] __asm__("d_09cf5e04");

class CN090c44dc {
public:
    int name(int v, bool flag) __asm__("FUN_090c44dc");
};

int CN090c44dc::name(int v, bool flag)
{
    if (flag) {
        switch (v) {
        case 1: return 4;
        case 2: return 4;
        case 3: return 4;
        case 4: return 4;
        case 5: return 4;
        case 6: return 4;
        case 7: return 4;
        case 8: return 4;
        case 9: return 4;
        case 10: return 4;
        case 11: return 4;
        case 12: return 4;
        case 13: return 4;
        }
    } else {
        switch (v) {
        case -1073741824: return 4;
        case -1073741823: return 4;
        case -1073741822: return 4;
        case -1073741821: return 4;
        case -1073741820: return 4;
        case -1073741819: return 4;
        case -1073741818: return 4;
        case -1073741817: return 4;
        case -1073741816: return 4;
        case -1073741815: return 4;
        case -1073741814: return 4;
        case -1073741813: return 4;
        case -1073741812: return 4;
        }
    }
    enumFail(o09cf5e04, 8);
    return -1;
}
