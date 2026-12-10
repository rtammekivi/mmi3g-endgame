/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
struct O { char *vt; };
O *FUN_08c5dddc(int, int, int);
O *FUN_08c5e1f0(int, int, int);
O *FUN_08c65998(int, int, int, int, int *);
typedef int (*Fn)(void *);

int FUN_091f975c(int a, int b)
{
    int r = 0;
    int x = 0;
    O *o = FUN_08c65998(a, b, 0, 13, &x);
    if (o && x)
        r = (*(Fn *)(o->vt + 108))(o);
    return r;
}

int FUN_091f98b4(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 1);
    if (o)
        r = (*(Fn *)(o->vt + 112))(o);
    return r;
}

int FUN_091f98e8(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 2);
    if (o)
        r = (*(Fn *)(o->vt + 108))(o);
    return r;
}

int FUN_091f991c(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 3);
    if (o)
        r = (*(Fn *)(o->vt + 96))(o);
    return r;
}

int FUN_091f9950(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 4);
    if (o)
        r = (*(Fn *)(o->vt + 112))(o);
    return r;
}

int FUN_091f9a94(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 1);
    if (o)
        r = (*(Fn *)(o->vt + 112))(o);
    return r;
}

int FUN_091f9ac8(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 2);
    if (o)
        r = (*(Fn *)(o->vt + 108))(o);
    return r;
}

int FUN_091f9afc(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 3);
    if (o)
        r = (*(Fn *)(o->vt + 124))(o);
    return r;
}

int FUN_091f9b30(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 4);
    if (o)
        r = (*(Fn *)(o->vt + 96))(o);
    return r;
}

int FUN_091f9b64(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 5);
    if (o)
        r = (*(Fn *)(o->vt + 112))(o);
    return r;
}

int FUN_091f9ce0(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 1);
    if (o)
        r = (*(Fn *)(o->vt + 112))(o);
    return r;
}

int FUN_091f9d14(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 2);
    if (o)
        r = (*(Fn *)(o->vt + 108))(o);
    return r;
}

int FUN_091f9d48(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 3);
    if (o)
        r = (*(Fn *)(o->vt + 124))(o);
    return r;
}

int FUN_091f9d7c(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 4);
    if (o)
        r = (*(Fn *)(o->vt + 112))(o);
    return r;
}

int FUN_091f9db0(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 5);
    if (o)
        r = (*(Fn *)(o->vt + 96))(o);
    return r;
}

int FUN_091f9de4(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 6);
    if (o)
        r = (*(Fn *)(o->vt + 112))(o);
    return r;
}

int FUN_091f9f5c(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 1);
    if (o)
        r = (*(Fn *)(o->vt + 112))(o);
    return r;
}

int FUN_091f9f90(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 2);
    if (o)
        r = (*(Fn *)(o->vt + 108))(o);
    return r;
}

int FUN_091f9fc4(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 4);
    if (o)
        r = (*(Fn *)(o->vt + 124))(o);
    return r;
}

int FUN_091f9ff8(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 5);
    if (o)
        r = (*(Fn *)(o->vt + 112))(o);
    return r;
}

int FUN_091fa02c(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 6);
    if (o)
        r = (*(Fn *)(o->vt + 96))(o);
    return r;
}

int FUN_091fa060(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 7);
    if (o)
        r = (*(Fn *)(o->vt + 96))(o);
    return r;
}

int FUN_091fa094(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 8);
    if (o)
        r = (*(Fn *)(o->vt + 96))(o);
    return r;
}

int FUN_091fa0c8(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 10);
    if (o)
        r = (*(Fn *)(o->vt + 124))(o);
    return r;
}

int FUN_091fa0fc(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 11);
    if (o)
        r = (*(Fn *)(o->vt + 108))(o);
    return r;
}

int FUN_091fa4a4(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 2);
    if (o)
        r = (*(Fn *)(o->vt + 112))(o);
    return r;
}

int FUN_091fa95c(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 3);
    if (o)
        r = (*(Fn *)(o->vt + 112))(o);
    return r;
}

int FUN_091fac48(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5dddc(a, b, 1);
    if (o)
        r = (*(Fn *)(o->vt + 112))(o);
    return r;
}

int FUN_091fac7c(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5dddc(a, b, 2);
    if (o)
        r = (*(Fn *)(o->vt + 108))(o);
    return r;
}

int FUN_091facb0(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5dddc(a, b, 3);
    if (o)
        r = (*(Fn *)(o->vt + 96))(o);
    return r;
}

int FUN_091face4(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5dddc(a, b, 4);
    if (o)
        r = (*(Fn *)(o->vt + 112))(o);
    return r;
}

int FUN_091fae28(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5dddc(a, b, 1);
    if (o)
        r = (*(Fn *)(o->vt + 112))(o);
    return r;
}

int FUN_091fae5c(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5dddc(a, b, 2);
    if (o)
        r = (*(Fn *)(o->vt + 108))(o);
    return r;
}

int FUN_091fae90(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5dddc(a, b, 3);
    if (o)
        r = (*(Fn *)(o->vt + 124))(o);
    return r;
}

int FUN_091faec4(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5dddc(a, b, 4);
    if (o)
        r = (*(Fn *)(o->vt + 96))(o);
    return r;
}

int FUN_091faef8(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5dddc(a, b, 5);
    if (o)
        r = (*(Fn *)(o->vt + 112))(o);
    return r;
}

int FUN_091faf2c(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5dddc(a, b, 7);
    if (o)
        r = (*(Fn *)(o->vt + 112))(o);
    return r;
}

int FUN_091fb0a8(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5dddc(a, b, 1);
    if (o)
        r = (*(Fn *)(o->vt + 112))(o);
    return r;
}

int FUN_091fb0dc(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5dddc(a, b, 2);
    if (o)
        r = (*(Fn *)(o->vt + 108))(o);
    return r;
}

int FUN_091fb110(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5dddc(a, b, 3);
    if (o)
        r = (*(Fn *)(o->vt + 124))(o);
    return r;
}

int FUN_091fb144(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5dddc(a, b, 4);
    if (o)
        r = (*(Fn *)(o->vt + 112))(o);
    return r;
}

int FUN_091fb178(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5dddc(a, b, 5);
    if (o)
        r = (*(Fn *)(o->vt + 96))(o);
    return r;
}

int FUN_091fb1ac(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5dddc(a, b, 6);
    if (o)
        r = (*(Fn *)(o->vt + 112))(o);
    return r;
}

int FUN_091fba24(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 1);
    if (o)
        r = (*(Fn *)(o->vt + 124))(o);
    return r;
}

int FUN_091fba58(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 3);
    if (o)
        r = (*(Fn *)(o->vt + 112))(o);
    return r;
}

int FUN_091fba8c(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5e1f0(a, b, 4);
    if (o)
        r = (*(Fn *)(o->vt + 108))(o);
    return r;
}

int FUN_091fbf3c(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5dddc(a, b, 1);
    if (o)
        r = (*(Fn *)(o->vt + 112))(o);
    return r;
}

int FUN_091fbf70(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5dddc(a, b, 2);
    if (o)
        r = (*(Fn *)(o->vt + 108))(o);
    return r;
}

int FUN_091fbfa4(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5dddc(a, b, 3);
    if (o)
        r = (*(Fn *)(o->vt + 124))(o);
    return r;
}

int FUN_091fbfd8(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5dddc(a, b, 4);
    if (o)
        r = (*(Fn *)(o->vt + 112))(o);
    return r;
}

int FUN_091fc00c(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5dddc(a, b, 5);
    if (o)
        r = (*(Fn *)(o->vt + 112))(o);
    return r;
}

int FUN_091fc040(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5dddc(a, b, 6);
    if (o)
        r = (*(Fn *)(o->vt + 96))(o);
    return r;
}

int FUN_091fc074(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5dddc(a, b, 7);
    if (o)
        r = (*(Fn *)(o->vt + 96))(o);
    return r;
}

int FUN_091fc0a8(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5dddc(a, b, 8);
    if (o)
        r = (*(Fn *)(o->vt + 112))(o);
    return r;
}

int FUN_091fc0dc(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5dddc(a, b, 9);
    if (o)
        r = (*(Fn *)(o->vt + 112))(o);
    return r;
}

int FUN_091fc110(int a, int b)
{
    int r = 0;
    O *o = FUN_08c5dddc(a, b, 13);
    if (o)
        r = (*(Fn *)(o->vt + 108))(o);
    return r;
}

int FUN_091fc8ac(int a, int b)
{
    int r = 0;
    int x = 0;
    O *o = FUN_08c65998(a, b, 0, 13, &x);
    if (o && x)
        r = (*(Fn *)(o->vt + 108))(o);
    return r;
}

}
