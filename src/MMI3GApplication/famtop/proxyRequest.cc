/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
struct Ev {
    char pad[52];
    int seq;
    int val;
    char s[4];
};
struct Q {
    char pad[16];
    int seq;
};
void post(Q *q, unsigned m, int seq, int a) __asm__("FUN_08094130");
Ev *newEv(Q *q, int k) __asm__("FUN_0922d6ec");
int assign(char *s, int c) __asm__("FUN_080b1208");
void queue(Q *q, Ev *e) __asm__("FUN_08093164");
int f0922dc4c(Q *self, int a, int *b, int c) __asm__("FUN_0922dc4c");
int f0922dc4c(Q *self, int a, int *b, int c)
{
    post(self, 0x80000000, ++self->seq, a);
    Ev *e = newEv(self, 0);
    e->val = *b;
    assign(e->s, c);
    e->seq = self->seq;
    queue(self, e);
    return self->seq;
}
