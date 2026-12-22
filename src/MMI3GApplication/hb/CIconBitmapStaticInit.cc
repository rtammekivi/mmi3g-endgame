/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

class CIconSource {
public:
    void construct() __asm__("FUN_08c83844");
    void destroy() __asm__("FUN_08c83918");
};

class CIconSourceRef {
public:
    void set(CIconSource *source) { m_source = source; }
    void destroy() __asm__("FUN_08c74f10");

private:
    CIconSource *m_source;
};

extern CIconSource emptyIconSource __asm__("d_09d0ad18");
extern CIconSourceRef emptyIcon __asm__("d_09d0ad48");

void staticInitEmptyIcon(int initialize, int priority) __asm__("FUN_08c74f80");

void staticInitEmptyIcon(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        emptyIcon.set(&emptyIconSource);
    if (int now = priority == 0xffff && initialize == 1)
        emptyIconSource.construct();
    if (int now = priority == 0xffff && initialize == 0)
        emptyIconSource.destroy();
    if (int now = priority == 0xffff && initialize == 0)
        emptyIcon.destroy();
}
