/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

struct Sub083517f4 {
    char m_pad[8];
    int m_state;
    int m_busy;
};

extern const CHBTraceInfo ti083517f4 __asm__("d_09cd8e70");
extern const char file083517f4[] __asm__("s_09490d08");
extern const char fmt083517f4[] __asm__("s_0949140c");
void a0834d9e0(char *p, char *self) __asm__("FUN_0834d9e0");
void b08350d7c(char *self, int v) __asm__("FUN_08350d7c");
void f083517f4(char *self) __asm__("FUN_083517f4");

void f083517f4(char *self)
{
    CHBTrace trace(&ti083517f4);
    Sub083517f4 *s = (Sub083517f4 *)(self + 64);
    if (s->m_state != 8) {
        hbAssertFailed(0x85, file083517f4);
    } else {
        trace.info(fmt083517f4);
        a0834d9e0(*(char **)(self + 32), self);
        s->m_busy = 1;
        b08350d7c(self, 0);
        s->m_busy = 0;
    }
}

struct Sub08353e4c {
    char m_pad[44];
    int m_state;
    int m_busy;
};

extern const CHBTraceInfo ti08353e4c __asm__("d_09cd8e8c");
extern const char file08353e4c[] __asm__("s_09491678");
extern const char fmt08353e4c[] __asm__("s_09491a68");
void a08351af0(char *p, char *self) __asm__("FUN_08351af0");
void b083526d4(char *self, int v) __asm__("FUN_083526d4");
void f08353e4c(char *self) __asm__("FUN_08353e4c");

void f08353e4c(char *self)
{
    CHBTrace trace(&ti08353e4c);
    Sub08353e4c *s = (Sub08353e4c *)(self + 64);
    if (s->m_state != 17) {
        hbAssertFailed(0xab, file08353e4c);
    } else {
        trace.info(fmt08353e4c);
        a08351af0(*(char **)(self + 32), self);
        s->m_busy = 1;
        b083526d4(self, 0);
        s->m_busy = 0;
    }
}

char *h084ec498(char *p) __asm__("FUN_084ec498");
void s0835a154(char *p, int v) __asm__("FUN_0835a154");
int q084e5430(char *p) __asm__("FUN_084e5430");
void t08c6d43a(char *p) __asm__("FUN_08c6d43a");
struct O0835faac {
    char m_pad[0xa10];
    int m_a10;
    const int &mode() const { return m_a10; }
};
struct S0835faac {
    char m_pad[4];
    O0835faac *m_4;
    char m_pad2[4];
    char *m_c;
};
void f0835faac(S0835faac *self) __asm__("FUN_0835faac");

void f0835faac(S0835faac *self)
{
    if (self->m_4->mode() == 4)
        s0835a154(h084ec498(self->m_c), 1);
    else
        s0835a154(h084ec498(self->m_c), 0);
    q084e5430(h084ec498(self->m_c));
    t08c6d43a(h084ec498(self->m_c));
}
