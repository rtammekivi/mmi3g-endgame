/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
int mp4_base_init(int x) __asm__("FUN_081346c0");
int mp4_open_obj(void *a, void *b, unsigned *type) __asm__("FUN_0812e820");
int mp4_open_avc_obj(void *a, void *b, unsigned *type) __asm__("FUN_0812e860");

int mp4_open_avc(void *a, void *b) __asm__("FUN_08130960");
int mp4_open_avc(void *a, void *b)
{
    int err;
    unsigned type;
    err = mp4_base_init(0);
    __asm__ volatile ("" : : "r" (b));
    if (err)
        return err;
    err = mp4_open_obj(a, b, &type);
    if (err)
        return err;
    if (type == 0x61766331)
        err = mp4_open_avc_obj(a, b, &type);
    return err;
}
