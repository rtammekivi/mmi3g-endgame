/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
struct K { int m0; int m4; int m8; };
void FUN_09037260(K *, int, int *);
int FUN_09037b60(void *, K *);
void FUN_09037276(K *);
void FUN_09038b54(K *, int, int *);
int FUN_09038e90(void *, K *);
void FUN_09038b6a(K *);
void FUN_0874a770(K *, int, int *);
int FUN_09043890(void *, K *);
void FUN_0874a786(K *);
void FUN_09046880(K *, int, int *);
int FUN_09047b7c(void *, K *);
void FUN_09046896(K *);
void FUN_090468a4(K *, int, int *);
int FUN_090485f8(void *, K *);
void FUN_090468ba(K *);
void FUN_0904aec0(K *, int, int *);
int FUN_0904b2f0(void *, K *);
void FUN_0904aed6(K *);
void FUN_093a5f66(K *, int, int *);
int FUN_093a6580(void *, K *);
void FUN_093a5f7c(K *);
int FUN_09037bb8(void *s, int a)
{
    K tmp;
    tmp.m8 = 0;
    FUN_09037260(&tmp, a, &tmp.m8);
    int r = FUN_09037b60(s, &tmp);
    FUN_09037276(&tmp);
    return r;
}

int FUN_09038ee8(void *s, int a)
{
    K tmp;
    tmp.m8 = 0;
    FUN_09038b54(&tmp, a, &tmp.m8);
    int r = FUN_09038e90(s, &tmp);
    FUN_09038b6a(&tmp);
    return r;
}

int FUN_090438e8(void *s, int a)
{
    K tmp;
    tmp.m8 = 0;
    FUN_0874a770(&tmp, a, &tmp.m8);
    int r = FUN_09043890(s, &tmp);
    FUN_0874a786(&tmp);
    return r;
}

int FUN_09047bd4(void *s, int a)
{
    K tmp;
    tmp.m8 = 0;
    FUN_09046880(&tmp, a, &tmp.m8);
    int r = FUN_09047b7c(s, &tmp);
    FUN_09046896(&tmp);
    return r;
}

int FUN_09048650(void *s, int a)
{
    K tmp;
    tmp.m8 = 0;
    FUN_090468a4(&tmp, a, &tmp.m8);
    int r = FUN_090485f8(s, &tmp);
    FUN_090468ba(&tmp);
    return r;
}

int FUN_0904b348(void *s, int a)
{
    K tmp;
    tmp.m8 = 0;
    FUN_0904aec0(&tmp, a, &tmp.m8);
    int r = FUN_0904b2f0(s, &tmp);
    FUN_0904aed6(&tmp);
    return r;
}

int FUN_093a65d8(void *s, int a)
{
    K tmp;
    tmp.m8 = 0;
    FUN_093a5f66(&tmp, a, &tmp.m8);
    int r = FUN_093a6580(s, &tmp);
    FUN_093a5f7c(&tmp);
    return r;
}

}
