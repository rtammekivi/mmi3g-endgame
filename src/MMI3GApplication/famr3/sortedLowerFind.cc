struct K;
struct C;
struct T {
    int n;
    void **at(int i) const __asm__("FUN_0807193c");
};
int cmpA(C *c, const void *a, const void *b) __asm__("FUN_08559c6c");
static inline int lessA(C *c, const K &k, void *e) { return cmpA(c, &k, e) < 0; }
int lowerA(const K &k, const T *t, C *c) __asm__("FUN_08559cac");
int lowerA(const K &k, const T *t, C *c)
{
    int first = 0;
    int len = t->n;
    while (len > 0) {
        int half = len / 2;
        int mid = first + half;
        if (lessA(c, k, *t->at(mid))) {
            first = mid + 1;
            len = len - half - 1;
        } else
            len = half;
    }
    return first;
}
struct LA : T {
    char pad[16];
    C *c() { return (C *)((char *)this + 20); }
    int find(const K &k) __asm__("FUN_08559d28");
};
int LA::find(const K &k)
{
    int i = lowerA(k, this, c());
    if (i >= n || cmpA(c(), *at(i), &k) != 0)
        i = -1;
    return i;
}
int cmpB(C *c, const void *a, const void *b) __asm__("FUN_085b0368");
static inline int lessB(C *c, const K &k, void *e) { return cmpB(c, &k, e) < 0; }
int lowerB(const K &k, const T *t, C *c) __asm__("FUN_085b03a4");
int lowerB(const K &k, const T *t, C *c)
{
    int first = 0;
    int len = t->n;
    while (len > 0) {
        int half = len / 2;
        int mid = first + half;
        if (lessB(c, k, *t->at(mid))) {
            first = mid + 1;
            len = len - half - 1;
        } else
            len = half;
    }
    return first;
}
struct LB : T {
    char pad[16];
    C *c() { return (C *)((char *)this + 20); }
    int find(const K &k) __asm__("FUN_085b0420");
};
int LB::find(const K &k)
{
    int i = lowerB(k, this, c());
    if (i >= n || cmpB(c(), *at(i), &k) != 0)
        i = -1;
    return i;
}
/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
