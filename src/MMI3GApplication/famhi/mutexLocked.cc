/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new */
int lockMutex(void *) __asm__("FUN_0804c770");
int unlockMutex(void *) __asm__("FUN_0804bd28");
struct MutexGuard {
    void *m;
    MutexGuard(void *p) : m(p) { lockMutex(p); }
    ~MutexGuard() { unlockMutex(m); }
};
struct IntList {
    int count;
    int indexOf(const int &v) __asm__("FUN_0807be4c");
    void insert(int i, int n, const int *v) __asm__("FUN_0805f480");
};
void f09261474(char *self, int a, IntList *l) __asm__("FUN_09261474");
void f09261474(char *self, int a, IntList *l)
{
    MutexGuard g(self + 32);
    int t1 = a;
    if (l->indexOf(t1) == -1) {
        int t = a;
        l->insert(l->count, 1, &t);
    }
}
void g0931de2c(char *, int, int) __asm__("FUN_0931dd50");
void f0931de2c(char *self) __asm__("FUN_0931de2c");
void f0931de2c(char *self)
{
    lockMutex(self + 8);
    g0931de2c(self, 3, 0);
    unlockMutex(self + 8);
}
int f0931de68(char *self) __asm__("FUN_0931de68");
int f0931de68(char *self)
{
    lockMutex(self + 8);
    int r = *(int *)self == 0;
    unlockMutex(self + 8);
    return r;
}
int f0931df7c(char *self) __asm__("FUN_0931df7c");
int f0931df7c(char *self)
{
    lockMutex(self + 8);
    int r = *(int *)(self + 20);
    if (!r)
        unlockMutex(self + 8);
    return r;
}
struct V0931e0b4 {
    virtual ~V0931e0b4();
};
struct S0931e0b4 {
    V0931e0b4 *m_0;
    int m_4;
    int mtx[5];
    V0931e0b4 *m_28;
};
int f0931e0b4(S0931e0b4 *self) __asm__("FUN_0931e0b4");
int f0931e0b4(S0931e0b4 *self)
{
    lockMutex(self->mtx);
    if (self->m_28)
        delete self->m_28;
    self->m_28 = self->m_0;
    unlockMutex(self->mtx);
    return self->m_28 != 0;
}
int f09353844(char *self, short *out) __asm__("FUN_09353844");
int f09353844(char *self, short *out)
{
    *out = 0;
    lockMutex(self + 36);
    int err = 1;
    char *p = *(char **)(self + 32);
    if (p) {
        err = 0;
        *out = *(short *)(p + 44);
    }
    unlockMutex(self + 36);
    return err;
}
int g09284700(char *, char *) __asm__("FUN_092846c0");
void f09284700(char *self) __asm__("FUN_09284700");
void f09284700(char *self)
{
    lockMutex(self + 0x3d90);
    char *p = self + 0x17c;
    if (*(int *)(p + 44)) {
        g09284700(self + 0x168, self + 0x188);
        *(int *)(p + 44) = 0;
    }
    unlockMutex(self + 0x3d90);
    *(int *)(self + 8) = 0;
}
void f09261530(char *self, int a, IntList *l) __asm__("FUN_09261530");
void f09261530(char *self, int a, IntList *l)
{
    MutexGuard g(self + 32);
    int t1 = a;
    if (l->indexOf(t1) == -1) {
        int t = a;
        l->insert(l->count, 1, &t);
    }
}
void f092615ec(char *self, int a, IntList *l) __asm__("FUN_092615ec");
void f092615ec(char *self, int a, IntList *l)
{
    MutexGuard g(self + 32);
    int t1 = a;
    if (l->indexOf(t1) == -1) {
        int t = a;
        l->insert(l->count, 1, &t);
    }
}
void f092616a8(char *self, int a, IntList *l) __asm__("FUN_092616a8");
void f092616a8(char *self, int a, IntList *l)
{
    MutexGuard g(self + 32);
    int t1 = a;
    if (l->indexOf(t1) == -1) {
        int t = a;
        l->insert(l->count, 1, &t);
    }
}
void f09261764(char *self, int a, IntList *l) __asm__("FUN_09261764");
void f09261764(char *self, int a, IntList *l)
{
    MutexGuard g(self + 32);
    int t1 = a;
    if (l->indexOf(t1) == -1) {
        int t = a;
        l->insert(l->count, 1, &t);
    }
}
void f09261820(char *self, int a, IntList *l) __asm__("FUN_09261820");
void f09261820(char *self, int a, IntList *l)
{
    MutexGuard g(self + 32);
    int t1 = a;
    if (l->indexOf(t1) == -1) {
        int t = a;
        l->insert(l->count, 1, &t);
    }
}
