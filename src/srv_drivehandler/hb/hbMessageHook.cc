/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */

extern "C" unsigned __stackavail();
#define alloca(size) ((((size) + 3) & ~3) < __stackavail() ? __builtin_alloca(size) : 0)
void hbRunHook(int id, void *data, unsigned size) __asm__("FUN_080561bc");
extern int hooksEnabled __asm__("d_0807fa98");

unsigned hbAlignedSize(unsigned size) __asm__("FUN_08056114");

void hbRunMessageHook(const int &message) __asm__("FUN_0805bf90");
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
