/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-gcse */

struct Y0804c420 {
    virtual ~Y0804c420();
};

struct L0804c420 {
    int count;
    char m4[16];
};

Y0804c420 **last0804c420(L0804c420 *list) __asm__("FUN_0804c32c");
void resize0804c420(L0804c420 *list, int n, const int *v) __asm__("FUN_0804c3b4");

struct X0804c420 {
    int m0;
    int m4;
    L0804c420 list;
    Y0804c420 *m28;
    void clear() __asm__("FUN_0804c420");
};

void X0804c420::clear()
{
    for (;;) {
        if (list.count <= 0)
            break;
        delete *last0804c420(&list);
    }
    int z = 0;
    resize0804c420(&list, 0, &z);
    if (m28) {
        delete m28;
        m28 = 0;
    }
}
