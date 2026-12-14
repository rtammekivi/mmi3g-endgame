/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
void snd(char *, char *) __asm__("FUN_08093164");
struct Seq { char m_0[16]; int m_16; };
void trc(Seq *, unsigned, int, int) __asm__("FUN_08094130");
char *mk09125ae0(char *, int) __asm__("FUN_091258a8");
int f09125ae0(Seq *self, int p1, const void *p2, int p3) __asm__("FUN_09125ae0");
int f09125ae0(Seq *self, int p1, const void *p2, int p3)
{
    trc(self, 0x80000006, ++self->m_16, p1);
    char *m = mk09125ae0((char *)self, 9);
    char *q = m + 372;
    *(int *)(q + 32) = *(const int *)p2;
    *(int *)(q + 36) = p3;
    *(int *)(m + 52) = self->m_16;
    snd((char *)self, m);
    return self->m_16;
}

char *mk09125bac(char *, int) __asm__("FUN_091258a8");
int f09125bac(Seq *self, int p1, const void *p2, int p3) __asm__("FUN_09125bac");
int f09125bac(Seq *self, int p1, const void *p2, int p3)
{
    trc(self, 0x80000005, ++self->m_16, p1);
    char *m = mk09125bac((char *)self, 6);
    char *q = m + 372;
    *(int *)(q + 32) = *(const int *)p2;
    *(int *)(q + 44) = p3;
    *(int *)(m + 52) = self->m_16;
    snd((char *)self, m);
    return self->m_16;
}

char *mk09125d5c(char *, int) __asm__("FUN_091258a8");
int f09125d5c(Seq *self, int p1, const void *p2, int p3) __asm__("FUN_09125d5c");
int f09125d5c(Seq *self, int p1, const void *p2, int p3)
{
    trc(self, 0x8000000d, ++self->m_16, p1);
    char *m = mk09125d5c((char *)self, 15);
    char *q = m + 372;
    *(int *)(q + 32) = *(const int *)p2;
    *(int *)(q + 36) = p3;
    *(int *)(m + 52) = self->m_16;
    snd((char *)self, m);
    return self->m_16;
}

char *mk09125e28(char *, int) __asm__("FUN_091258a8");
int f09125e28(Seq *self, int p1, const void *p2, int p3) __asm__("FUN_09125e28");
int f09125e28(Seq *self, int p1, const void *p2, int p3)
{
    trc(self, 0x8000000e, ++self->m_16, p1);
    char *m = mk09125e28((char *)self, 17);
    char *q = m + 372;
    *(int *)(q + 32) = *(const int *)p2;
    *(int *)(q + 44) = p3;
    *(int *)(m + 52) = self->m_16;
    snd((char *)self, m);
    return self->m_16;
}

char *mk09185b8c(char *, int) __asm__("FUN_09185548");
int f09185b8c(Seq *self, int p1, int p2, int p3) __asm__("FUN_09185b8c");
int f09185b8c(Seq *self, int p1, int p2, int p3)
{
    trc(self, 0x80000002, ++self->m_16, p1);
    char *m = mk09185b8c((char *)self, 26);
    char *q = m + 56;
    *(int *)(q + 8) = p2;
    *(int *)(q + 12) = p3;
    *(int *)(m + 52) = self->m_16;
    snd((char *)self, m);
    return self->m_16;
}

char *mk091cd768(char *, int) __asm__("FUN_091cd650");
int f091cd768(Seq *self, int p1, int p2, int p3) __asm__("FUN_091cd768");
int f091cd768(Seq *self, int p1, int p2, int p3)
{
    trc(self, 0x80000001, ++self->m_16, p1);
    char *m = mk091cd768((char *)self, 1);
    char *q = m + 56;
    *(int *)(q + 12) = p2;
    *(int *)(q + 16) = p3;
    *(int *)(m + 52) = self->m_16;
    snd((char *)self, m);
    return self->m_16;
}
