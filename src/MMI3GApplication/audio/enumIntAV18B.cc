/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");
extern char o09cf5e04[] __asm__("d_09cf5e04");

class CN090cb8c8 {
public:
    int name(int v, bool flag) __asm__("FUN_090cb8c8");
};

class CN090d6294 {
public:
    int name(int v, bool flag) __asm__("FUN_090d6294");
};

class CN090e8088 {
public:
    int name(int v, bool flag) __asm__("FUN_090e8088");
};

class CN090ee1b0 {
public:
    int name(int v, bool flag) __asm__("FUN_090ee1b0");
};

class CN091177ac {
public:
    int name(int v, bool flag) __asm__("FUN_091177ac");
};

int CN090cb8c8::name(int v, bool flag)
{
    int r;
    if (flag) {
        switch (v) {
        case 1: { r = -1073741824; goto out; }
        case 2: { r = -1073741823; goto out; }
        case 1000: { r = 0; goto out; }
        }
    } else {
        switch (v) {
        case -1073741824: { r = 1; goto out; }
        case -1073741823: { r = 2; goto out; }
        case 0: { r = 1000; goto out; }
        }
    }
    enumFail(o09cf5e04, 8);
    r = -1;
out:
    return r;
}

int CN090d6294::name(int v, bool flag)
{
    int r;
    if (flag) {
        switch (v) {
        case 1: { r = -1073741824; goto out; }
        case 2: { r = -1073741823; goto out; }
        case 3: { r = -1073741822; goto out; }
        case 1000: { r = 0; goto out; }
        case 1001: { r = 1; goto out; }
        case 1002: { r = 2; goto out; }
        case 2000: { r = -2147483648; goto out; }
        case 2001: { r = -2147483647; goto out; }
        case 2002: { r = -2147483646; goto out; }
        }
    } else {
        switch (v) {
        case -2147483648: { r = 2000; goto out; }
        case -2147483647: { r = 2001; goto out; }
        case -2147483646: { r = 2002; goto out; }
        case -1073741824: { r = 1; goto out; }
        case -1073741823: { r = 2; goto out; }
        case -1073741822: { r = 3; goto out; }
        case 0: { r = 1000; goto out; }
        case 1: { r = 1001; goto out; }
        case 2: { r = 1002; goto out; }
        }
    }
    enumFail(o09cf5e04, 8);
    r = -1;
out:
    return r;
}

int CN090e8088::name(int v, bool flag)
{
    int r;
    if (flag) {
        switch (v) {
        case 1000: { r = 0; goto out; }
        case 2000: { r = -2147483648; goto out; }
        case 2001: { r = -2147483647; goto out; }
        }
    } else {
        switch (v) {
        case -2147483648: { r = 2000; goto out; }
        case -2147483647: { r = 2001; goto out; }
        case 0: { r = 1000; goto out; }
        }
    }
    enumFail(o09cf5e04, 8);
    r = -1;
out:
    return r;
}

int CN090ee1b0::name(int v, bool flag)
{
    int r;
    if (flag) {
        switch (v) {
        case 1: { r = -1073741824; goto out; }
        case 1000: { r = 0; goto out; }
        case 1001: { r = 1; goto out; }
        case 1002: { r = 2; goto out; }
        }
    } else {
        switch (v) {
        case -1073741824: { r = 1; goto out; }
        case 0: { r = 1000; goto out; }
        case 1: { r = 1001; goto out; }
        case 2: { r = 1002; goto out; }
        }
    }
    enumFail(o09cf5e04, 8);
    r = -1;
out:
    return r;
}

int CN091177ac::name(int v, bool flag)
{
    int r;
    if (flag) {
        switch (v) {
        case 1: { r = -1073741824; goto out; }
        case 2: { r = -1073741823; goto out; }
        case 3: { r = -1073741822; goto out; }
        case 4: { r = -1073741821; goto out; }
        case 1000: { r = 0; goto out; }
        case 1001: { r = 1; goto out; }
        }
    } else {
        switch (v) {
        case -1073741824: { r = 1; goto out; }
        case -1073741823: { r = 2; goto out; }
        case -1073741822: { r = 3; goto out; }
        case -1073741821: { r = 4; goto out; }
        case 0: { r = 1000; goto out; }
        case 1: { r = 1001; goto out; }
        }
    }
    enumFail(o09cf5e04, 8);
    r = -1;
out:
    return r;
}
