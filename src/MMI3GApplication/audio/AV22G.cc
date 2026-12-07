/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");
extern char o09cf5e04[] __asm__("d_09cf5e04");
extern const char p099aa124[] __asm__("d_099aa124");
extern const char p099a9e0c[] __asm__("s_099a9e0c");
extern const char p099a9e30[] __asm__("s_099a9e30");
extern const char p099a9e58[] __asm__("s_099a9e58");
extern const char p099a9e7c[] __asm__("s_099a9e7c");
extern const char p099a9ea8[] __asm__("s_099a9ea8");
extern const char p099a9ed8[] __asm__("s_099a9ed8");
extern const char p099a9efc[] __asm__("s_099a9efc");
extern const char p099a9f20[] __asm__("s_099a9f20");
extern const char p099a9f48[] __asm__("s_099a9f48");
extern const char p099a9f70[] __asm__("s_099a9f70");
extern const char p099a9f9c[] __asm__("s_099a9f9c");
extern const char p099a9fc4[] __asm__("s_099a9fc4");
extern const char p099a9fe8[] __asm__("s_099a9fe8");
extern const char p099aa00c[] __asm__("s_099aa00c");
extern const char p099aa020[] __asm__("s_099aa020");
extern const char p099aa034[] __asm__("s_099aa034");
extern const char p099aa044[] __asm__("s_099aa044");
extern const char p099aa060[] __asm__("s_099aa060");
extern const char p099aa07c[] __asm__("s_099aa07c");
extern const char p099aa090[] __asm__("s_099aa090");
extern const char p099aa0a4[] __asm__("s_099aa0a4");
extern const char p099aa0bc[] __asm__("s_099aa0bc");
extern const char p099aa0d0[] __asm__("s_099aa0d0");
extern const char p099aa0ec[] __asm__("s_099aa0ec");
extern const char p099aa100[] __asm__("s_099aa100");
extern const char p099aa114[] __asm__("s_099aa114");

class CN090c4360 {
public:
    const char *name(int v, bool flag) __asm__("FUN_090c4360");
};

const char *CN090c4360::name(int v, bool flag)
{
    if (flag) {
        switch (v) {
        case 1: return p099a9e0c;
        case 2: return p099a9e30;
        case 3: return p099a9e58;
        case 4: return p099a9e7c;
        case 5: return p099a9ea8;
        case 6: return p099a9ed8;
        case 7: return p099a9efc;
        case 8: return p099a9f20;
        case 9: return p099a9f48;
        case 10: return p099a9f70;
        case 11: return p099a9f9c;
        case 12: return p099a9fc4;
        case 13: return p099a9fe8;
        }
    } else {
        switch (v) {
        case -1073741824: return p099aa00c;
        case -1073741823: return p099aa020;
        case -1073741822: return p099aa034;
        case -1073741821: return p099aa044;
        case -1073741820: return p099aa060;
        case -1073741819: return p099aa07c;
        case -1073741818: return p099aa090;
        case -1073741817: return p099aa0a4;
        case -1073741816: return p099aa0bc;
        case -1073741815: return p099aa0d0;
        case -1073741814: return p099aa0ec;
        case -1073741813: return p099aa100;
        case -1073741812: return p099aa114;
        }
    }
    enumFail(o09cf5e04, 8);
    return p099aa124;
}
