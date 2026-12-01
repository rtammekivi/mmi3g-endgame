/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
void cx_static_init(int init, int prio) __asm__("FUN_08273d80");

void cx_global_ctor() __asm__("FUN_08275320");
void cx_global_ctor()
{
    cx_static_init(1, 0xffff);
}

void cx_global_dtor() __asm__("FUN_08275340");
void cx_global_dtor()
{
    cx_static_init(0, 0xffff);
}

void cx_m0(char *p) __asm__("FUN_08274380");
void cx_t0(char *p) __asm__("FUN_08275360");
void cx_t0(char *p)
{
    cx_m0(p + *(int *)(*(char **)p - 40));
}

void cx_m1(char *p) __asm__("FUN_08274540");
void cx_t1(char *p) __asm__("FUN_08275380");
void cx_t1(char *p)
{
    cx_m1(p + *(int *)(*(char **)p - 40));
}

void cx_m2(char *p) __asm__("FUN_08274740");
void cx_t2(char *p) __asm__("FUN_082753a0");
void cx_t2(char *p)
{
    cx_m2(p + *(int *)(*(char **)p - 28));
}

void cx_m3(char *p) __asm__("FUN_082747c0");
void cx_t3(char *p) __asm__("FUN_082753c0");
void cx_t3(char *p)
{
    cx_m3(p + *(int *)(*(char **)p - 36));
}

void cx_m4(char *p) __asm__("FUN_08274820");
void cx_t4(char *p) __asm__("FUN_082753e0");
void cx_t4(char *p)
{
    cx_m4(p + *(int *)(*(char **)p - 32));
}

void cx_m5(char *p) __asm__("FUN_08274920");
void cx_t5(char *p) __asm__("FUN_08275400");
void cx_t5(char *p)
{
    cx_m5(p + *(int *)(*(char **)p - 12));
}

void cx_m6(char *p) __asm__("FUN_08274c40");
void cx_t6(char *p) __asm__("FUN_08275420");
void cx_t6(char *p)
{
    cx_m6(p + *(int *)(*(char **)p - 16));
}

void cx_m7(char *p) __asm__("FUN_08274cc0");
void cx_t7(char *p) __asm__("FUN_08275440");
void cx_t7(char *p)
{
    cx_m7(p + *(int *)(*(char **)p - 20));
}

void cx_m8(char *p) __asm__("FUN_08274e40");
void cx_t8(char *p) __asm__("FUN_08275460");
void cx_t8(char *p)
{
    cx_m8(p + *(int *)(*(char **)p - 24));
}
