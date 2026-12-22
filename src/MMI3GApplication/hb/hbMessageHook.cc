/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __stackavail=0x0804a080 */
extern "C" unsigned __stackavail();
#define alloca(size) ((((size) + 3) & ~3) < __stackavail() ? __builtin_alloca(size) : 0)
void hbRunHook(int id, void *data, unsigned size) __asm__("FUN_0807f834");
extern int hooksEnabled __asm__("d_09a31820");

unsigned hbAlignedSize(unsigned size) __asm__("FUN_0806fee8");
unsigned hbAlignedSize(unsigned size)
{
    unsigned rest = size & 3;
    if (rest)
        return size - rest + 4;
    return size;
}

void hbRunMessageHook(const int &message) __asm__("FUN_0806ff08");
void hbRunMessageHook(const int &message)
{
    if (hooksEnabled) {
        unsigned size = hbAlignedSize(sizeof(message));
        int *data = size ? (int *)alloca(size) : 0;
        if (data) {
            *data = message;
            hbRunHook(2, data, size);
        }
    }
}
