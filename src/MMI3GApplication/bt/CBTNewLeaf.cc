/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
int N0807e738(int) __asm__("FUN_0807e738");
void C0848b598(int, int, int, int) __asm__("FUN_0848b598");
void C0848eba0(int, int, int, int) __asm__("FUN_0848eba0");
void C0848be30(int, int, int) __asm__("FUN_0848be30");
void C0848cbd8(int, int, int) __asm__("FUN_0848cbd8");
void C0848d458(int, int, int) __asm__("FUN_0848d458");
void C0848ebd0(int, int, int) __asm__("FUN_0848ebd0");

int FUN_08489650(int a, int b)
{
    int p = N0807e738(0xb8);
    if (p)
        C0848b598(p, b + 8, 0x202, *(int *)b);
    return p;
}

int FUN_0848de48(int a, int b)
{
    int p = N0807e738(112);
    if (p)
        C0848eba0(p, b + 8, 0x202, *(int *)b);
    return p;
}

int FUN_0848be6c(int a, int b)
{
    int p = N0807e738(0xb8);
    if (p)
        C0848be30(p, b, a);
    return p;
}

int FUN_0848cc40(int a, int b)
{
    int p = N0807e738(0x9c);
    if (p)
        C0848cbd8(p, a, b);
    return p;
}

int FUN_0848d610(int a, int b)
{
    int p = N0807e738(104);
    if (p)
        C0848d458(p, b, a);
    return p;
}

int FUN_0848ed88(int a, int b)
{
    int p = N0807e738(112);
    if (p)
        C0848ebd0(p, b, a);
    return p;
}
}
