/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");
extern char o09cf5e04[] __asm__("d_09cf5e04");

class CN090ffbc8 {
public:
    int name(int v, bool flag) __asm__("FUN_090ffbc8");
};

class CN09104278 {
public:
    int name(int v, bool flag) __asm__("FUN_09104278");
};

class CN09106178 {
public:
    int name(int v, bool flag) __asm__("FUN_09106178");
};

int CN090ffbc8::name(int v, bool flag)
{
    int r;
    if (flag) {
        switch (v) {
        case 1: { r = -1073741813; goto out; }
        case 2: { r = -1073741824; goto out; }
        case 3: { r = -1073741823; goto out; }
        case 4: { r = -1073741822; goto out; }
        case 5: { r = -1073741821; goto out; }
        case 6: { r = -1073741820; goto out; }
        case 7: { r = -1073741819; goto out; }
        case 8: { r = -1073741818; goto out; }
        case 9: { r = -1073741817; goto out; }
        case 10: { r = -1073741816; goto out; }
        case 11: { r = -1073741815; goto out; }
        case 12: { r = -1073741814; goto out; }
        case 13: { r = -1073741812; goto out; }
        case 1000: { r = 0; goto out; }
        case 2000: { r = -2147483648; goto out; }
        }
    } else {
        switch (v) {
        case -2147483648: return 2000;
        case -1073741824: return 2;
        case -1073741823: return 3;
        case -1073741822: return 4;
        case -1073741821: return 5;
        case -1073741820: return 6;
        case -1073741819: return 7;
        case -1073741818: return 8;
        case -1073741817: return 9;
        case -1073741816: return 10;
        case -1073741815: return 11;
        case -1073741814: return 12;
        case -1073741813: return 1;
        case -1073741812: return 13;
        case 0: return 1000;
        }
    }
    enumFail(o09cf5e04, 8);
    r = -1;
out:
    return r;
}

int CN09104278::name(int v, bool flag)
{
    int r;
    if (flag) {
        switch (v) {
        case 1000: { r = 1; goto out; }
        case 1001: { r = 0; goto out; }
        case 1002: { r = 2; goto out; }
        case 1003: { r = 3; goto out; }
        case 1004: { r = 4; goto out; }
        case 1005: { r = 5; goto out; }
        case 2000: { r = -2147483648; goto out; }
        case 2001: { r = -2147483647; goto out; }
        case 2002: { r = -2147483646; goto out; }
        case 2003: { r = -2147483645; goto out; }
        case 2004: { r = -2147483644; goto out; }
        }
    } else {
        switch (v) {
        case -2147483648: return 2000;
        case -2147483647: return 2001;
        case -2147483646: return 2002;
        case -2147483645: return 2003;
        case -2147483644: return 2004;
        case 0: return 1001;
        case 1: return 1000;
        case 2: return 1002;
        case 3: return 1003;
        case 4: return 1004;
        case 5: return 1005;
        }
    }
    enumFail(o09cf5e04, 8);
    r = -1;
out:
    return r;
}

int CN09106178::name(int v, bool flag)
{
    int r;
    if (flag) {
        switch (v) {
        case 1: { r = -1073741824; goto out; }
        case 2: { r = -1073741823; goto out; }
        case 3: { r = -1073741822; goto out; }
        case 4: { r = -1073741821; goto out; }
        case 5: { r = -1073741820; goto out; }
        case 6: { r = -1073741819; goto out; }
        case 1000: { r = 0; goto out; }
        case 1001: { r = 1; goto out; }
        case 2000: { r = -2147483648; goto out; }
        case 2001: { r = -2147483647; goto out; }
        case 2002: { r = -2147483646; goto out; }
        case 2003: { r = -2147483645; goto out; }
        }
    } else {
        switch (v) {
        case -2147483648: return 2000;
        case -2147483647: return 2001;
        case -2147483646: return 2002;
        case -2147483645: return 2003;
        case -1073741824: return 1;
        case -1073741823: return 2;
        case -1073741822: return 3;
        case -1073741821: return 4;
        case -1073741820: return 5;
        case -1073741819: return 6;
        case 0: return 1000;
        case 1: return 1001;
        }
    }
    enumFail(o09cf5e04, 8);
    r = -1;
out:
    return r;
}
