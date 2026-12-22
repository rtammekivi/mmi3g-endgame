/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CInfoStack {
public:
    void construct(const long long &mark) __asm__("FUN_08e72c44");
    void destroy() __asm__("FUN_08e72da8");
};

class CInfoTable {
public:
    void construct(const long long &mark) __asm__("FUN_08e72c78");
    void destroy() __asm__("FUN_08e72dd8");
};

int clearMemory(void *data, int value, unsigned size) __asm__("FUN_0804b7cc");

extern CInfoStack infoStack __asm__("d_09d11748");
extern CInfoTable infoTable __asm__("d_09d116f8");
extern int infoFlags[64] __asm__("d_09d115f8");

void staticInitBareFD(int initialize, int priority) __asm__("FUN_08e72e08");

void staticInitBareFD(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        infoStack.construct(0);
    if (int now = priority == 0xffff && initialize == 1)
        infoTable.construct(0);
    if (int now = priority == 0xffff && initialize == 1)
        clearMemory(infoFlags, 0, 256);
    if (int now = priority == 0xffff && initialize == 0)
        infoTable.destroy();
    if (int now = priority == 0xffff && initialize == 0)
        infoStack.destroy();
}
