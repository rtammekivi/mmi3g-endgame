/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
int mp4_base_init(int x) __asm__("FUN_081346c0");
int mp4_open_obj(void *a, void *b, void **out) __asm__("FUN_0812e820");

int mp4_open(void *a, void *b) __asm__("FUN_08130e40");
int mp4_open(void *a, void *b)
{
    int err;
    void *obj;
    err = mp4_base_init(0);
    __asm__ volatile ("" : : "r" (b));
    if (err)
        return err;
    err = mp4_open_obj(a, b, &obj);
    if (err)
        return err;
    return 0;
}
