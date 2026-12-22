/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBChannel {
public:
    void construct() __asm__("FUN_08073cdc");
    void destroy() {}
};

extern CHBChannel hbInvalidChannel __asm__("d_09a6b3b0");

void staticInitChannel(int initialize, int priority) __asm__("FUN_08073da4");

void staticInitChannel(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        hbInvalidChannel.construct();
    if (int now = priority == 0xffff && initialize == 0)
        hbInvalidChannel.destroy();
}
