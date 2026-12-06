/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

extern char vt_0971ba08[] __asm__("d_0971ba08");
extern char vt_954fd94[] __asm__("d_0954fd94");
extern char vt_9a31390[] __asm__("d_09a31390");

void base_080757a0(int *p) __asm__("FUN_080757a0");
int base_0853930c(int *p) __asm__("FUN_0853930c");
int base_08539884(int *p) __asm__("FUN_08539884");

extern "C" {
void FUN_089c0458(int *a)
{
    *a = (int)vt_0971ba08;
    base_080757a0(a);
}

void FUN_0852f080(int *a)
{
    *a = (int)vt_954fd94;
    base_080757a0(a);
}

void FUN_08539364(int *a)
{
    a[0] = (int)vt_9a31390;
    a[1] = (int)vt_9a31390;
    base_0853930c(a);
}

void FUN_085398c8(int *a)
{
    a[0] = (int)vt_9a31390;
    a[1] = (int)vt_9a31390;
    a[2] = (int)vt_9a31390;
    base_08539884(a);
}
}
