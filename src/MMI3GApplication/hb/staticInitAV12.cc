/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

extern int guard09060934 __asm__("d_09a5cc80");
extern int obj09060934[] __asm__("d_09d7e018");
extern const char *ptr09060934 __asm__("d_09a5cc88");
extern int var09060934 __asm__("d_09a5cc84");
extern const char str09060934[] __asm__("d_0998b43c");
int *get09060934() __asm__("FUN_09060934");

int *get09060934()
{
    if (!guard09060934) {
        ptr09060934 = str09060934;
        obj09060934[0] = 6;
        obj09060934[2] = 6;
        obj09060934[1] = 0;
        obj09060934[3] = 0;
        obj09060934[6] = var09060934;
        obj09060934[7] = (int)str09060934;
        obj09060934[4] = 0;
        obj09060934[5] = 0;
        guard09060934 = 1;
    }
    return obj09060934;
}

extern int guard09065c18 __asm__("d_09a5cc8c");
extern int obj09065c18[] __asm__("d_09d7e068");
extern const char *ptrA09065c18 __asm__("d_09a5cc90");
extern const char *ptrB09065c18 __asm__("d_09a5cc94");
extern const char strA09065c18[] __asm__("d_0998b764");
extern const char strB09065c18[] __asm__("d_0998b778");
int *get09065c18() __asm__("FUN_09065c18");

int *get09065c18()
{
    if (!guard09065c18) {
        ptrA09065c18 = strA09065c18;
        ptrB09065c18 = strB09065c18;
        obj09065c18[0] = 54;
        obj09065c18[1] = 5;
        obj09065c18[2] = 30;
        obj09065c18[3] = 5;
        obj09065c18[6] = (int)strA09065c18;
        obj09065c18[7] = (int)strB09065c18;
        obj09065c18[4] = 5;
        obj09065c18[5] = 0;
        guard09065c18 = 1;
    }
    return obj09065c18;
}

extern int guard090803ec __asm__("d_09a5cda4");
extern int obj090803ec[] __asm__("d_09d7e41c");
extern const char *ptrA090803ec __asm__("d_09a5cda8");
extern const char *ptrB090803ec __asm__("d_09a5cdac");
extern const char strA090803ec[] __asm__("d_0998e6e0");
extern const char strB090803ec[] __asm__("d_0998e6e8");
int *get090803ec() __asm__("FUN_090803ec");

int *get090803ec()
{
    if (!guard090803ec) {
        ptrA090803ec = strA090803ec;
        ptrB090803ec = strB090803ec;
        obj090803ec[0] = 2;
        obj090803ec[1] = 2;
        obj090803ec[2] = 8;
        obj090803ec[3] = 2;
        obj090803ec[6] = (int)strA090803ec;
        obj090803ec[7] = (int)strB090803ec;
        obj090803ec[4] = 1;
        obj090803ec[5] = 0;
        guard090803ec = 1;
    }
    return obj090803ec;
}
