/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
int FUN_09244124(void *, int);
int FUN_0925bcd4(void *, int);
int FUN_092647dc(void *, int);
int FUN_092faa54(void *, int);
int FUN_092fc094(void *, int);
int FUN_0933335c(void *, int);
int FUN_0933f2f8(void *, int);
void FUN_09244440(void *, int, int);
void FUN_0925c974(void *, int, int);
void FUN_092661f0(void *, int, int);
void FUN_092ff79c(void *, int, int);
void FUN_093008e4(void *, int, int);
void FUN_0933fee4(void *, int, int);
void FUN_0934a5d4(void *, int, int);
void FUN_092444a0(void *s, int k)
{
    int i = FUN_09244124(s, k);
    if (i >= 0)
        FUN_09244440(s, i, i);
}

void FUN_0925ca08(void *s, int k)
{
    int i = FUN_0925bcd4(s, k);
    if (i >= 0)
        FUN_0925c974(s, i, i);
}

void FUN_09266284(void *s, int k)
{
    int i = FUN_092647dc(s, k);
    if (i >= 0)
        FUN_092661f0(s, i, i);
}

void FUN_092ff7fc(void *s, int k)
{
    int i = FUN_092faa54(s, k);
    if (i >= 0)
        FUN_092ff79c(s, i, i);
}

void FUN_09300954(void *s, int k)
{
    int i = FUN_092fc094(s, k);
    if (i >= 0)
        FUN_093008e4(s, i, i);
}

void FUN_0933ff60(void *s, int k)
{
    int i = FUN_0933f2f8(s, k);
    if (i >= 0)
        FUN_0933fee4(s, i, i);
}

void FUN_0934a644(void *s, int k)
{
    int i = FUN_0933335c(s, k);
    if (i >= 0)
        FUN_0934a5d4(s, i, i);
}

}
