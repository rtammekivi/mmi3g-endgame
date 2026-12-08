/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing  -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZdaPv=0x0807e79c _Znaj=0x0807e760 */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbAssertFailed2(int line, const char *file) __asm__("FUN_08084d14");
void hbFatal(int line, const char *file, const char *text) __asm__("FUN_0807eebc");
extern const char t083512d8[] __asm__("s_0949134c");
extern const char f083512d8[] __asm__("s_09490d08");
extern const char f08351af0[] __asm__("s_09491678");
void g083512d8(char *a, char *b) __asm__("FUN_08351138");
void operator delete[](void *);

void fwd083512d8(char *self, char *b) __asm__("FUN_083512d8");
void fwd083512d8(char *self, char *b)
{
    if (*(int *)(b + 20) == 0)
        g083512d8(self, b);
    else
        hbFatal(0x9f5, f083512d8, t083512d8);
}

void set08351af0(char *self, int v) __asm__("FUN_08351af0");
void set08351af0(char *self, int v)
{
    int cur = *(int *)(self + 4);
    if (cur != 0) {
        if (v != cur) {
            hbAssertFailed2(0xbe, f08351af0);
            return;
        }
    }
    *(int *)(self + 4) = v;
}

void clr083692d4(char **self) __asm__("FUN_083692d4");
void clr083692d4(char **self)
{
    if (*self)
        operator delete[](*self);
    self[1] = 0;
}

void fill0836f4d4(char *self) __asm__("FUN_0836f4d4");
void fill0836f4d4(char *self)
{
    for (unsigned char i = 0; i <= 7; i++)
        *(int *)(self + i * 4 + 0xe4) = 1;
}

int get0837e258(char *self, const unsigned char *p) __asm__("FUN_0837e258");

struct B09014 {
    char *m_data;
    int m_n;
};
void g08368fe4(B09014 *s) __asm__("FUN_08368fe4");
void *operator new[](unsigned);
void init08369014(B09014 *self, int n) __asm__("FUN_08369014");
void init08369014(B09014 *self, int n)
{
    self->m_data = 0;
    self->m_n = n;
    self->m_data = (char *)operator new[](n * 2);
    g08368fe4(self);
}
