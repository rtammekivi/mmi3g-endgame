/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void keyInit085d7d30(int *k, void *p) __asm__("FUN_085d7d20");
void *at085d7d30(void *self, int i) __asm__("FUN_085d6120");
int search085d7d30(void *base, int n, int key, int *k) __asm__("FUN_085d7ca8");
int cmp085d7d84(void *self, void *elem, int key) __asm__("FUN_085d7c8c");
int f085d7d30(char *self, int key) __asm__("FUN_085d7d30");
int f085d7d84(char *self, int key) __asm__("FUN_085d7d84");

int f085d7d30(char *self, int key)
{
    int k;
    keyInit085d7d30(&k, self + 76);
    int n = *(int *)self;
    void *base = n > 0 ? at085d7d30(self, 0) : 0;
    return search085d7d30(base, n, key, &k);
}

int f085d7d84(char *self, int key)
{
    int idx = f085d7d30(self, key);
    if (idx >= *(int *)self || cmp085d7d84(self + 76, at085d7d30(self, idx), key))
        idx = -1;
    return idx;
}

void keyInit085d928c(int *k, void *p) __asm__("FUN_085d927c");
void *at085d928c(void *self, int i) __asm__("FUN_085d5d28");
int search085d928c(void *base, int n, int key, int *k) __asm__("FUN_085d7c14");
int f085d928c(char *self, int key) __asm__("FUN_085d928c");

int f085d928c(char *self, int key)
{
    int k;
    keyInit085d928c(&k, self + 44);
    int n = *(int *)self;
    void *base = n > 0 ? at085d928c(self, 0) : 0;
    return search085d928c(base, n, key, &k);
}
