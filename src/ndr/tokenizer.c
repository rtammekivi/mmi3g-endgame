#include <string.h>

typedef struct CTokenizer {
    char *mBuf;
    int mF4;
    int mPos;
    const char *mDelims;
    int mF10;
    int mValid;
    int mCount;
    int mCaseSensitive;
} CTokenizer;

int strnicmpN(const char *a, const char *b, int n) __asm__("FUN_080807ee");
void skipDelims(CTokenizer *t) __asm__("FUN_08080f8c");
int tokNext(int a, int b, int c, int d) __asm__("FUN_08080f00");
void pairInit(int *p) __asm__("FUN_0808092c");
int pairLookup(int *p, int *out, int key) __asm__("FUN_0808094a");
int blockFree(int a, void *p, int n) __asm__("FUN_08089fdc");

int tokCompare(CTokenizer *t, const char *a, const char *b, int n) __asm__("FUN_080814ac");
int tokCompare(CTokenizer *t, const char *a, const char *b, int n)
{
    if (t->mCaseSensitive)
        return strncmp(a, b, n);
    return strnicmpN(a, b, n);
}

int tokMatch(CTokenizer *t, const char *s) __asm__("FUN_080814e0");
int tokMatch(CTokenizer *t, const char *s)
{
    if (s) {
        int len = strlen(s);
        if (tokCompare(t, t->mBuf + t->mPos, s, len) == 0) {
            t->mPos += len;
            skipDelims(t);
            t->mCount++;
            return 1;
        }
    }
    return 0;
}

int tokNextAny(int a, int b, int c) __asm__("FUN_08081550");
int tokNextAny(int a, int b, int c)
{
    return tokNext(a, b, c, 0);
}

struct Pair {
    long long a;
    long long b;
    int valid;
};
void pairReset(struct Pair *p) __asm__("FUN_08081568");
void pairReset(struct Pair *p)
{
    p->a = 0;
    p->b = 0;
    p->valid = 1;
    pairInit((int *)p);
}

int pairValue(int *p, int key) __asm__("FUN_0808158c");
int pairValue(int *p, int key)
{
    int v;
    if (pairLookup(p, &v, key) < 0) {
        p[4] = 0;
        return 0;
    }
    return v;
}

void freeBuffer(void *p, int n) __asm__("FUN_080815c8");
void freeBuffer(void *p, int n)
{
    if (p == 0 || n < 1)
        return;
    blockFree(0, p, n);
    p = 0;
}
