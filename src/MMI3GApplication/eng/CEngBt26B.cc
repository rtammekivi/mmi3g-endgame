/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 */
void operator delete(void *);

extern char vt0891831c[] __asm__("d_096c9738");
extern char vt0891831cb[] __asm__("d_096c9770");
char *g1_0891831c(char *) __asm__("FUN_08754e2c");
void g3_0891831c(char *, char *) __asm__("FUN_08c6e32c");
void g4_0891831c(char *, char *) __asm__("FUN_08c6f068");
void g5_0891831c(char *, int) __asm__("FUN_0891818c");
void g6_0891831c(char *) __asm__("FUN_08094ab4");
void g7_0891831c(char *) __asm__("FUN_08905c74");
void g8_0891831c(char *) __asm__("FUN_080857fc");
void g9_0891831c(char *) __asm__("FUN_080b43a4");

void d089183e4(char *self) __asm__("FUN_089183e4");
void d089183e4(char *self)
{
    *(char **)self = vt0891831c;
    *(char **)(self + 16) = vt0891831cb;
    char *t = g1_0891831c(*(char **)(self + 36));
    g3_0891831c(t, self);
    g4_0891831c(*(char **)(self + 36), self);
    char **p = (char **)(self + 116);
    for (int i = 0; i < 2; i++, p++) {
        if (*p) {
            g5_0891831c(self, i);
            char *o = *p;
            if (o) {
                g6_0891831c(o);
                operator delete(o);
            }
            *p = 0;
        }
    }
    g7_0891831c(self + 56);
    g8_0891831c(self + 16);
    g9_0891831c(self);
}
