/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
struct C { int x; };
int FUN_09037b0c(void *, int);
void *FUN_090372f0(void *, int);
int FUN_09037690(void *, void *, int);
int FUN_09038e3c(void *, int);
void *FUN_09038bd0(void *, int);
int FUN_09038d78(void *, void *, int);
int FUN_0874a8a8(void *, int);
void *FUN_0874a860(void *, int);
int FUN_0874a7cc(void *, void *, int);
int FUN_09047b28(void *, int);
void *FUN_09046ce8(void *, int);
int FUN_0904794c(void *, void *, int);
int FUN_090485a4(void *, int);
void *FUN_09046d6c(void *, int);
int FUN_090479e0(void *, void *, int);
int FUN_0904b29c(void *, int);
void *FUN_0904b034(void *, int);
int FUN_0904b1fc(void *, void *, int);
int FUN_093a652c(void *, int);
void *FUN_093a6018(void *, int);
int FUN_093a6488(void *, void *, int);
int FUN_093a7e90(void *, int);
void *FUN_093a7ab8(void *, int);
int FUN_093a7df4(void *, void *, int);
int FUN_093b45f4(void *, int);
void *FUN_093b419c(void *, int);
int FUN_093b4554(void *, void *, int);
struct SFUN_09037b60 { int count; int pad[5]; C cmp; };

int FUN_09037b60(SFUN_09037b60 *s, int k)
{
    int idx = FUN_09037b0c(s, k);
    if (idx >= s->count || FUN_09037690(&s->cmp, FUN_090372f0(s, idx), k))
        idx = -1;
    return idx;
}

struct SFUN_09038e90 { int count; int pad[5]; C cmp; };

int FUN_09038e90(SFUN_09038e90 *s, int k)
{
    int idx = FUN_09038e3c(s, k);
    if (idx >= s->count || FUN_09038d78(&s->cmp, FUN_09038bd0(s, idx), k))
        idx = -1;
    return idx;
}

struct SFUN_09043890 { int count; int pad[5]; C cmp; };

int FUN_09043890(SFUN_09043890 *s, int k)
{
    int idx = FUN_0874a8a8(s, k);
    if (idx >= s->count || FUN_0874a7cc(&s->cmp, FUN_0874a860(s, idx), k))
        idx = -1;
    return idx;
}

struct SFUN_09047b7c { int count; int pad[5]; C cmp; };

int FUN_09047b7c(SFUN_09047b7c *s, int k)
{
    int idx = FUN_09047b28(s, k);
    if (idx >= s->count || FUN_0904794c(&s->cmp, FUN_09046ce8(s, idx), k))
        idx = -1;
    return idx;
}

struct SFUN_090485f8 { int count; int pad[5]; C cmp; };

int FUN_090485f8(SFUN_090485f8 *s, int k)
{
    int idx = FUN_090485a4(s, k);
    if (idx >= s->count || FUN_090479e0(&s->cmp, FUN_09046d6c(s, idx), k))
        idx = -1;
    return idx;
}

struct SFUN_0904b2f0 { int count; int pad[5]; C cmp; };

int FUN_0904b2f0(SFUN_0904b2f0 *s, int k)
{
    int idx = FUN_0904b29c(s, k);
    if (idx >= s->count || FUN_0904b1fc(&s->cmp, FUN_0904b034(s, idx), k))
        idx = -1;
    return idx;
}

struct SFUN_093a6580 { int count; int pad[5]; C cmp; };

int FUN_093a6580(SFUN_093a6580 *s, int k)
{
    int idx = FUN_093a652c(s, k);
    if (idx >= s->count || FUN_093a6488(&s->cmp, FUN_093a6018(s, idx), k))
        idx = -1;
    return idx;
}

struct SFUN_093a7ee4 { int count; int pad[9]; C cmp; };

int FUN_093a7ee4(SFUN_093a7ee4 *s, int k)
{
    int idx = FUN_093a7e90(s, k);
    if (idx >= s->count || FUN_093a7df4(&s->cmp, FUN_093a7ab8(s, idx), k))
        idx = -1;
    return idx;
}

struct SFUN_093b4648 { int count; int pad[5]; C cmp; };

int FUN_093b4648(SFUN_093b4648 *s, int k)
{
    int idx = FUN_093b45f4(s, k);
    if (idx >= s->count || FUN_093b4554(&s->cmp, FUN_093b419c(s, idx), k))
        idx = -1;
    return idx;
}

}
