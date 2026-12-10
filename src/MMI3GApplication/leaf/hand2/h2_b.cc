/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
extern char d_09da5320[];
void FUN_093bc5e8(void *, void *);
void FUN_093b7054(int);
void *FUN_093bc8cc(unsigned short);
void FUN_093bc97c(void);

void FUN_093b7160(void *p)
{
    if (p) {
        FUN_093bc5e8(d_09da5320, p);
        FUN_093b7054(9);
    }
}

void *FUN_093b6f80(int n)
{
    void *p = FUN_093bc8cc((unsigned short)n);
    if (!p)
        FUN_093bc97c();
    return p;
}
}
