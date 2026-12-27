/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
struct SMapExtent {
    int m_width;
    int m_height;
};

extern long long initCount __asm__("d_09a61774");
extern SMapExtent invalidExtent __asm__("d_09a64004");

void initInvalidExtent() __asm__("FUN_080bbd00");

void initInvalidExtent()
{
    if (++initCount == 1) {
        invalidExtent.m_width = 0;
        invalidExtent.m_height = 0;
    }
}
