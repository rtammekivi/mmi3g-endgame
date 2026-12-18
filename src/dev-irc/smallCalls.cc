/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

void * FUN_0806bc14_7806(void *) __asm__("FUN_0806bc14");
void * FUN_0806bc24_7806(void *) __asm__("FUN_0806bc24");
void FUN_08066e10_9116(int, void *) __asm__("FUN_08066e10");
void FUN_08066e40_9116(int, void *) __asm__("FUN_08066e40");
void FUN_080675a4_7752(int) __asm__("FUN_080675a4");

void f08066e20(void *p) __asm__("FUN_08066e20");
void f08066e20(void *p)
{
    FUN_08066e10_9116(0, FUN_0806bc24_7806(p));
}

void f08066e50(void *p) __asm__("FUN_08066e50");
void f08066e50(void *p)
{
    FUN_08066e40_9116(0, FUN_0806bc14_7806(p));
}

void f080675b4() __asm__("FUN_080675b4");
void f080675b4()
{
    FUN_080675a4_7752(0);
}
