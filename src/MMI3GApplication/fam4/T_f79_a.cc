/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct K086a2548 { char b[8]; };
void kc086a2548(K086a2548 *) __asm__("FUN_086a13c0");
void kd086a2548(K086a2548 *) __asm__("FUN_086a13d6");
int find086a2548(char *, K086a2548 *) __asm__("FUN_086a2150");
char *at086a2548(char *, int) __asm__("FUN_086a16a4");
int use086a2548(char *, K086a2548 *) __asm__("FUN_086a13e4");
int other086a2548(char *, K086a2548 *) __asm__("FUN_086a24d4");
void f086a2548(char *self) __asm__("FUN_086a2548");
void f086a2548(char *self)
{
    K086a2548 k;
    kc086a2548(&k);
    int i = find086a2548(self, &k);
    if (i >= 0)
        use086a2548(at086a2548(self, i), &k);
    else
        other086a2548(self, &k);
    kd086a2548(&k);
}

struct K086bd750 { char b[8]; };
void kc086bd750(K086bd750 *) __asm__("FUN_086bcd1c");
void kd086bd750(K086bd750 *) __asm__("FUN_086bcd44");
int find086bd750(char *, K086bd750 *) __asm__("FUN_086bd228");
char *at086bd750(char *, int) __asm__("FUN_086bcf28");
int use086bd750(char *, K086bd750 *) __asm__("FUN_086bcd5c");
int other086bd750(char *, K086bd750 *) __asm__("FUN_086bd6dc");
void f086bd750(char *self) __asm__("FUN_086bd750");
void f086bd750(char *self)
{
    K086bd750 k;
    kc086bd750(&k);
    int i = find086bd750(self, &k);
    if (i >= 0)
        use086bd750(at086bd750(self, i), &k);
    else
        other086bd750(self, &k);
    kd086bd750(&k);
}

struct K086ccfe0 { char b[8]; };
void kc086ccfe0(K086ccfe0 *) __asm__("FUN_086cc612");
void kd086ccfe0(K086ccfe0 *) __asm__("FUN_086cc628");
int find086ccfe0(char *, K086ccfe0 *) __asm__("FUN_086ccc50");
char *at086ccfe0(char *, int) __asm__("FUN_0866cc5c");
int use086ccfe0(char *, K086ccfe0 *) __asm__("FUN_086cc636");
int other086ccfe0(char *, K086ccfe0 *) __asm__("FUN_086ccf6c");
void f086ccfe0(char *self) __asm__("FUN_086ccfe0");
void f086ccfe0(char *self)
{
    K086ccfe0 k;
    kc086ccfe0(&k);
    int i = find086ccfe0(self, &k);
    if (i >= 0)
        use086ccfe0(at086ccfe0(self, i), &k);
    else
        other086ccfe0(self, &k);
    kd086ccfe0(&k);
}

struct K086fe478 { char b[24]; };
void kc086fe478(K086fe478 *) __asm__("FUN_086fd768");
void kd086fe478(K086fe478 *) __asm__("FUN_086fd788");
int find086fe478(char *, K086fe478 *) __asm__("FUN_086fe168");
char *at086fe478(char *, int) __asm__("FUN_086fa014");
int use086fe478(char *, K086fe478 *) __asm__("FUN_086fd798");
int other086fe478(char *, K086fe478 *) __asm__("FUN_086fe404");
void f086fe478(char *self) __asm__("FUN_086fe478");
void f086fe478(char *self)
{
    K086fe478 k;
    kc086fe478(&k);
    int i = find086fe478(self, &k);
    if (i >= 0)
        use086fe478(at086fe478(self, i), &k);
    else
        other086fe478(self, &k);
    kd086fe478(&k);
}
