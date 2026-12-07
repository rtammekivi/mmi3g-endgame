/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct Obj {
    int m_0;
};

int lower086f3064(Obj *self, const void *key) __asm__("FUN_086f3010");
int at086f3064(Obj *self, int i) __asm__("FUN_086f26fc");
int cmp086f3064(char *list, int e, const void *key) __asm__("FUN_086f2e68");
int find086f3064(Obj *self, const void *key) __asm__("FUN_086f3064");

int find086f3064(Obj *self, const void *key)
{
    int idx = lower086f3064(self, key);
    if (idx >= self->m_0 || cmp086f3064((char *)self + 28, at086f3064(self, idx), key))
        idx = -1;
    return idx;
}

int lower086f45f0(Obj *self, const void *key) __asm__("FUN_086f459c");
int at086f45f0(Obj *self, int i) __asm__("FUN_086f448c");
int cmp086f45f0(char *list, int e, const void *key) __asm__("FUN_086f44fc");
int find086f45f0(Obj *self, const void *key) __asm__("FUN_086f45f0");

int find086f45f0(Obj *self, const void *key)
{
    int idx = lower086f45f0(self, key);
    if (idx >= self->m_0 || cmp086f45f0((char *)self + 24, at086f45f0(self, idx), key))
        idx = -1;
    return idx;
}

int lower086fa690(Obj *self, const void *key) __asm__("FUN_086fa650");
int at086fa690(Obj *self, int i) __asm__("FUN_0806c590");
int cmp086fa690(char *list, int e, const void *key) __asm__("FUN_08305d20");
int find086fa690(Obj *self, const void *key) __asm__("FUN_086fa690");

int find086fa690(Obj *self, const void *key)
{
    int idx = lower086fa690(self, key);
    if (idx >= self->m_0 || cmp086fa690((char *)self + 20, at086fa690(self, idx), key))
        idx = -1;
    return idx;
}

int lower086fe168(Obj *self, const void *key) __asm__("FUN_086fe114");
int at086fe168(Obj *self, int i) __asm__("FUN_086fa014");
int cmp086fe168(char *list, int e, const void *key) __asm__("FUN_086fde70");
int find086fe168(Obj *self, const void *key) __asm__("FUN_086fe168");

int find086fe168(Obj *self, const void *key)
{
    int idx = lower086fe168(self, key);
    if (idx >= self->m_0 || cmp086fe168((char *)self + 40, at086fe168(self, idx), key))
        idx = -1;
    return idx;
}
