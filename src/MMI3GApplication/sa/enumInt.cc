/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");
extern char o09cf5e04[] __asm__("d_09cf5e04");

class CN0905a6cc {
public:
    int name(int v, bool flag) __asm__("FUN_0905a6cc");
};

class CN0905a848 {
public:
    int name(int v, bool flag) __asm__("FUN_0905a848");
};

class CN0905cf78 {
public:
    int name(int v, bool flag) __asm__("FUN_0905cf78");
};

class CN0905d000 {
public:
    int name(int v, bool flag) __asm__("FUN_0905d000");
};

class CN09114f28 {
public:
    int name(int v, bool flag) __asm__("FUN_09114f28");
};

class CN09119c18 {
public:
    int name(int v, bool flag) __asm__("FUN_09119c18");
};

class CN091204c8 {
public:
    int name(int v, bool flag) __asm__("FUN_091204c8");
};

class CN09120594 {
public:
    int name(int v, bool flag) __asm__("FUN_09120594");
};

int CN0905a6cc::name(int v, bool flag)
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
        case 1000: return 0;
        case 1001: return 0;
        case 1002: return 0;
        case 1003: return 0;
        case 2000: return 3;
        case 2002: return 3;
        case 2003: return 3;
        case 2004: return 3;
        case 2001: return 2;
        }
    } else {
        switch (v) {
        case -2147483648: return 2;
        case -2147483647: return 3;
        case -2147483646: return 3;
        case -2147483645: return 3;
        case -2147483644: return 3;
        case -1073741824: return 4;
        case -1073741823: return 4;
        case -1073741822: return 4;
        case -1073741821: return 4;
        case -1073741820: return 4;
        case -1073741819: return 4;
        case -1073741818: return 4;
        case -1073741817: return 4;
        case 0: return 0;
        case 1: return 0;
        case 2: return 0;
        case 3: return 0;
        }
    }
    enumFail(o09cf5e04, 8);
    return -1;
}

int CN0905a848::name(int v, bool flag)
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
        case 7: { r = -1073741818; goto out; }
        case 8: { r = -1073741817; goto out; }
        case 1000: { r = 1; goto out; }
        case 1001: { r = 2; goto out; }
        case 1002: { r = 3; goto out; }
        case 1003: { r = 0; goto out; }
        case 2000: { r = -2147483647; goto out; }
        case 2001: { r = -2147483648; goto out; }
        case 2002: { r = -2147483646; goto out; }
        case 2003: { r = -2147483645; goto out; }
        case 2004: { r = -2147483644; goto out; }
        }
    } else {
        switch (v) {
        case -2147483648: return 2001;
        case -2147483647: return 2000;
        case -2147483646: return 2002;
        case -2147483645: return 2003;
        case -2147483644: return 2004;
        case -1073741824: return 1;
        case -1073741823: return 2;
        case -1073741822: return 3;
        case -1073741821: return 4;
        case -1073741820: return 5;
        case -1073741819: return 6;
        case -1073741818: return 7;
        case -1073741817: return 8;
        case 0: return 1003;
        case 1: return 1000;
        case 2: return 1001;
        case 3: return 1002;
        }
    }
    enumFail(o09cf5e04, 8);
    r = -1;
out:
    return r;
}

int CN0905cf78::name(int v, bool flag)
{
    if (flag) {
        switch (v) {
        case 1: return 4;
        case 2: return 4;
        case 1000: return 0;
        case 2000: return 3;
        }
    } else {
        switch (v) {
        case -2147483648: return 3;
        case -1073741824: return 4;
        case -1073741823: return 4;
        case 0: return 0;
        }
    }
    enumFail(o09cf5e04, 8);
    return -1;
}

int CN0905d000::name(int v, bool flag)
{
    int r;
    if (flag) {
        switch (v) {
        case 1: { r = -1073741824; goto out; }
        case 2: { r = -1073741823; goto out; }
        case 1000: { r = 0; goto out; }
        case 2000: { r = -2147483648; goto out; }
        }
    } else {
        switch (v) {
        case -2147483648: return 2000;
        case -1073741824: return 1;
        case -1073741823: return 2;
        case 0: return 1000;
        }
    }
    enumFail(o09cf5e04, 8);
    r = -1;
out:
    return r;
}

int CN09114f28::name(int v, bool flag)
{
    if (flag) {
        switch (v) {
        case 1000: return 0;
        case 1001: return 0;
        case 1002: return 0;
        case 1003: return 0;
        case 1004: return 0;
        case 1005: return 0;
        case 1006: return 0;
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
        case 14: return 4;
        case 2000: return 3;
        case 2001: return 3;
        case 2002: return 3;
        case 2003: return 3;
        case 2004: return 3;
        case 2005: return 3;
        case 2006: return 3;
        }
    } else {
        switch (v) {
        case -2147483648: return 3;
        case -2147483647: return 3;
        case -2147483646: return 3;
        case -2147483645: return 3;
        case -2147483644: return 3;
        case -2147483643: return 3;
        case -2147483642: return 3;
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
        case -1073741811: return 4;
        case 0: return 0;
        case 1: return 0;
        case 2: return 0;
        case 3: return 0;
        case 4: return 0;
        case 5: return 0;
        case 6: return 0;
        }
    }
    enumFail(o09cf5e04, 8);
    return -1;
}

int CN09119c18::name(int v, bool flag)
{
    if (flag) {
        switch (v) {
        case 2005: return -2147483643;
        case 2004: return -2147483644;
        case 2003: return -2147483645;
        case 2002: return -2147483646;
        case 2001: return -2147483647;
        case 2000: return -2147483648;
        case 1017: return 17;
        case 1016: return 16;
        case 1015: return 15;
        case 1014: return 14;
        case 1013: return 13;
        case 1012: return 11;
        case 1011: return 10;
        case 1010: return 9;
        case 1009: return 8;
        case 1008: return 7;
        case 1007: return 6;
        case 1006: return 5;
        case 1005: return 4;
        case 1004: return 12;
        case 1003: return 3;
        case 1002: return 2;
        case 1001: return 1;
        case 1000: return 0;
        case 26: return -1073741799;
        case 25: return -1073741800;
        case 24: return -1073741801;
        case 23: return -1073741802;
        case 22: return -1073741803;
        case 21: return -1073741804;
        case 20: return -1073741810;
        case 19: return -1073741808;
        case 18: return -1073741809;
        case 17: return -1073741811;
        case 16: return -1073741813;
        case 15: return -1073741814;
        case 14: return -1073741815;
        case 13: return -1073741812;
        case 12: return -1073741816;
        case 11: return -1073741817;
        case 10: return -1073741806;
        case 9: return -1073741818;
        case 8: return -1073741807;
        case 7: return -1073741805;
        case 6: return -1073741819;
        case 5: return -1073741820;
        case 4: return -1073741821;
        case 3: return -1073741822;
        case 2: return -1073741823;
        case 1: return -1073741824;
        }
    } else {
        switch (v) {
        case 17: return 1017;
        case 16: return 1016;
        case 15: return 1015;
        case 14: return 1014;
        case 13: return 1013;
        case 12: return 1004;
        case 11: return 1012;
        case 10: return 1011;
        case 9: return 1010;
        case 8: return 1009;
        case 7: return 1008;
        case 6: return 1007;
        case 5: return 1006;
        case 4: return 1005;
        case 3: return 1003;
        case 2: return 1002;
        case 1: return 1001;
        case 0: return 1000;
        case -1073741799: return 26;
        case -1073741800: return 25;
        case -1073741801: return 24;
        case -1073741802: return 23;
        case -1073741803: return 22;
        case -1073741804: return 21;
        case -1073741805: return 7;
        case -1073741806: return 10;
        case -1073741807: return 8;
        case -1073741808: return 19;
        case -1073741809: return 18;
        case -1073741810: return 20;
        case -1073741811: return 17;
        case -1073741812: return 13;
        case -1073741813: return 16;
        case -1073741814: return 15;
        case -1073741815: return 14;
        case -1073741816: return 12;
        case -1073741817: return 11;
        case -1073741818: return 9;
        case -1073741819: return 6;
        case -1073741820: return 5;
        case -1073741821: return 4;
        case -1073741822: return 3;
        case -1073741823: return 2;
        case -1073741824: return 1;
        case -2147483643: return 2005;
        case -2147483644: return 2004;
        case -2147483645: return 2003;
        case -2147483646: return 2002;
        case -2147483647: return 2001;
        case -2147483648: return 2000;
        }
    }
    enumFail(o09cf5e04, 8);
    return -1;
}

int CN091204c8::name(int v, bool flag)
{
    if (flag) {
        switch (v) {
        case 1: return 4;
        case 2: return 4;
        case 1000: return 1;
        case 1001: return 1;
        case 1002: return 1;
        case 2000: return 2;
        case 2001: return 2;
        }
    } else {
        switch (v) {
        case -2147483648: return 2;
        case -2147483647: return 2;
        case -1073741824: return 4;
        case -1073741823: return 4;
        case 0: return 1;
        case 1: return 1;
        case 2: return 1;
        }
    }
    enumFail(o09cf5e04, 8);
    return -1;
}

int CN09120594::name(int v, bool flag)
{
    int r;
    if (flag) {
        switch (v) {
        case 1: { r = -1073741824; goto out; }
        case 2: { r = -1073741823; goto out; }
        case 1000: { r = 1; goto out; }
        case 1001: { r = 0; goto out; }
        case 1002: { r = 2; goto out; }
        case 2000: { r = -2147483647; goto out; }
        case 2001: { r = -2147483648; goto out; }
        }
    } else {
        switch (v) {
        case -2147483648: return 2001;
        case -2147483647: return 2000;
        case -1073741824: return 1;
        case -1073741823: return 2;
        case 0: return 1001;
        case 1: return 1000;
        case 2: return 1002;
        }
    }
    enumFail(o09cf5e04, 8);
    r = -1;
out:
    return r;
}
