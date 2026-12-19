/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void a082878ac(char *p) __asm__("FUN_08287284");
void *ms082878ac(void *p, int c, unsigned n) __asm__("FUN_0804b7cc");
void b082878ac(int *p) __asm__("FUN_08287228");
void c082878ac(char *p, int n) __asm__("FUN_08287118");
int d082878ac(void *k) __asm__("FUN_082870fc");
void e082878ac(void *a, int *p, int v) __asm__("FUN_08287140");
extern char k082878ac[] __asm__("d_09c9aec4");
void f082878ac(void *o, int b) __asm__("FUN_082878ac");
void f082878ac(void *o, int b)
{
    int buf[2];
    char *q = (char *)buf + 5;
    a082878ac(q);
    ms082878ac(buf, 0, sizeof(buf));
    buf[0] = 29;
    b082878ac(buf);
    if (!b)
        c082878ac(q, 16);
    e082878ac(o, buf, d082878ac(k082878ac));
}

void a08287928(char *p) __asm__("FUN_08287284");
void *ms08287928(void *p, int c, unsigned n) __asm__("FUN_0804b7cc");
void b08287928(int *p) __asm__("FUN_08287228");
void c08287928(char *p, int n) __asm__("FUN_08287118");
int d08287928(void *k) __asm__("FUN_082870fc");
void e08287928(void *a, int *p, int v) __asm__("FUN_08287140");
extern char k08287928[] __asm__("d_09c9aec4");
void f08287928(void *o, int b) __asm__("FUN_08287928");
void f08287928(void *o, int b)
{
    int buf[2];
    char *q = (char *)buf + 5;
    a08287928(q);
    ms08287928(buf, 0, sizeof(buf));
    buf[0] = 30;
    b08287928(buf);
    if (!b)
        c08287928(q, 16);
    e08287928(o, buf, d08287928(k08287928));
}
