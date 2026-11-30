/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssPbap {
    void *owner;
    int f4;
    int f8;
    int count;
};

int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");

extern const char key_handle[] __asm__("s_0837161c");

int BssPbap_GetHandle(struct BssPbap *inst, void *gcf, int *out) __asm__("FUN_081bc3a4");

int BssPbap_GetHandle(struct BssPbap *inst, void *gcf, int *out)
{
    int ret = 0;
    int *h = 0;

    if (GCFStruct_GetInteger(gcf, key_handle, &h) != 0 || *h <= 0 || *h > inst->count)
        ret = 1;
    else if (out != 0)
        *out = *h;
    return ret;
}
