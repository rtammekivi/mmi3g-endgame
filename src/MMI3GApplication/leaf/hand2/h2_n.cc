/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
struct C { int x; };
int FUN_08090050(void *, int);
void *FUN_09009734(void *, int);
int FUN_0808f93c(void *, void *, int);
void FUN_0900c260(void *, int, int, int);
int FUN_08090298(void *, int);
void *FUN_0900976c(void *, int);
int FUN_0808fd28(void *, void *, int);
void FUN_0900c510(void *, int, int, int);
int FUN_0874b510(void *, int);
void *FUN_09034558(void *, int);
int FUN_0874b45c(void *, void *, int);
void FUN_090364d0(void *, int, int, int);
int FUN_09037b0c(void *, int);
void *FUN_09037534(void *, int);
int FUN_09037690(void *, void *, int);
void FUN_090384d0(void *, int, int, int);
int FUN_09038e3c(void *, int);
void *FUN_09038c1c(void *, int);
int FUN_09038d78(void *, void *, int);
void FUN_090391b0(void *, int, int, int);
int FUN_09047b28(void *, int);
void *FUN_09046d34(void *, int);
int FUN_0904794c(void *, void *, int);
void FUN_090482e8(void *, int, int, int);
int FUN_090485a4(void *, int);
void *FUN_09046db8(void *, int);
int FUN_090479e0(void *, void *, int);
void FUN_09049b7c(void *, int, int, int);
int FUN_0904b29c(void *, int);
void *FUN_0904b1c4(void *, int);
int FUN_0904b1fc(void *, void *, int);
void FUN_0904b424(void *, int, int, int);
int FUN_093a652c(void *, int);
void *FUN_093a609c(void *, int);
int FUN_093a6488(void *, void *, int);
void FUN_093a6954(void *, int, int, int);
int FUN_093a7e90(void *, int);
void *FUN_093a7af0(void *, int);
int FUN_093a7df4(void *, void *, int);
void FUN_093a8c98(void *, int, int, int);
int FUN_093b45f4(void *, int);
void *FUN_093b41d4(void *, int);
int FUN_093b4554(void *, void *, int);
void FUN_093b4960(void *, int, int, int);
struct SFUN_0900c3c8 { int count; int pad[4]; int f; int pad2[0]; C cmp; };

int FUN_0900c3c8(SFUN_0900c3c8 *s, int k)
{
    int added = 0;
    int idx = FUN_08090050(s, k);
    if (s->f != 0 || idx >= s->count || FUN_0808f93c(&s->cmp, FUN_09009734(s, idx), k)) {
        FUN_0900c260(s, idx, 1, k);
        added = 1;
    }
    return added;
}

struct SFUN_0900c678 { int count; int pad[4]; int f; int pad2[0]; C cmp; };

int FUN_0900c678(SFUN_0900c678 *s, int k)
{
    int added = 0;
    int idx = FUN_08090298(s, k);
    if (s->f != 0 || idx >= s->count || FUN_0808fd28(&s->cmp, FUN_0900976c(s, idx), k)) {
        FUN_0900c510(s, idx, 1, k);
        added = 1;
    }
    return added;
}

struct SFUN_0903663c { int count; int pad[5]; int f; int pad2[0]; C cmp; };

int FUN_0903663c(SFUN_0903663c *s, int k)
{
    int added = 0;
    int idx = FUN_0874b510(s, k);
    if (s->f != 0 || idx >= s->count || FUN_0874b45c(&s->cmp, FUN_09034558(s, idx), k)) {
        FUN_090364d0(s, idx, 1, k);
        added = 1;
    }
    return added;
}

struct SFUN_09038638 { int count; int pad[4]; int f; int pad2[0]; C cmp; };

int FUN_09038638(SFUN_09038638 *s, int k)
{
    int added = 0;
    int idx = FUN_09037b0c(s, k);
    if (s->f != 0 || idx >= s->count || FUN_09037690(&s->cmp, FUN_09037534(s, idx), k)) {
        FUN_090384d0(s, idx, 1, k);
        added = 1;
    }
    return added;
}

struct SFUN_09039318 { int count; int pad[4]; int f; int pad2[0]; C cmp; };

int FUN_09039318(SFUN_09039318 *s, int k)
{
    int added = 0;
    int idx = FUN_09038e3c(s, k);
    if (s->f != 0 || idx >= s->count || FUN_09038d78(&s->cmp, FUN_09038c1c(s, idx), k)) {
        FUN_090391b0(s, idx, 1, k);
        added = 1;
    }
    return added;
}

struct SFUN_09048450 { int count; int pad[4]; int f; int pad2[0]; C cmp; };

int FUN_09048450(SFUN_09048450 *s, int k)
{
    int added = 0;
    int idx = FUN_09047b28(s, k);
    if (s->f != 0 || idx >= s->count || FUN_0904794c(&s->cmp, FUN_09046d34(s, idx), k)) {
        FUN_090482e8(s, idx, 1, k);
        added = 1;
    }
    return added;
}

struct SFUN_09049ce4 { int count; int pad[4]; int f; int pad2[0]; C cmp; };

int FUN_09049ce4(SFUN_09049ce4 *s, int k)
{
    int added = 0;
    int idx = FUN_090485a4(s, k);
    if (s->f != 0 || idx >= s->count || FUN_090479e0(&s->cmp, FUN_09046db8(s, idx), k)) {
        FUN_09049b7c(s, idx, 1, k);
        added = 1;
    }
    return added;
}

struct SFUN_0904b58c { int count; int pad[4]; int f; int pad2[0]; C cmp; };

int FUN_0904b58c(SFUN_0904b58c *s, int k)
{
    int added = 0;
    int idx = FUN_0904b29c(s, k);
    if (s->f != 0 || idx >= s->count || FUN_0904b1fc(&s->cmp, FUN_0904b1c4(s, idx), k)) {
        FUN_0904b424(s, idx, 1, k);
        added = 1;
    }
    return added;
}

struct SFUN_093a6abc { int count; int pad[4]; int f; int pad2[0]; C cmp; };

int FUN_093a6abc(SFUN_093a6abc *s, int k)
{
    int added = 0;
    int idx = FUN_093a652c(s, k);
    if (s->f != 0 || idx >= s->count || FUN_093a6488(&s->cmp, FUN_093a609c(s, idx), k)) {
        FUN_093a6954(s, idx, 1, k);
        added = 1;
    }
    return added;
}

struct SFUN_093a8e04 { int count; int pad[8]; int f; int pad2[0]; C cmp; };

int FUN_093a8e04(SFUN_093a8e04 *s, int k)
{
    int added = 0;
    int idx = FUN_093a7e90(s, k);
    if (s->f != 0 || idx >= s->count || FUN_093a7df4(&s->cmp, FUN_093a7af0(s, idx), k)) {
        FUN_093a8c98(s, idx, 1, k);
        added = 1;
    }
    return added;
}

struct SFUN_093b4ac8 { int count; int pad[4]; int f; int pad2[0]; C cmp; };

int FUN_093b4ac8(SFUN_093b4ac8 *s, int k)
{
    int added = 0;
    int idx = FUN_093b45f4(s, k);
    if (s->f != 0 || idx >= s->count || FUN_093b4554(&s->cmp, FUN_093b41d4(s, idx), k)) {
        FUN_093b4960(s, idx, 1, k);
        added = 1;
    }
    return added;
}

}
