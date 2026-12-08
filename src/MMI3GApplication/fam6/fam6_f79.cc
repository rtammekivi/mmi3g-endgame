/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct K088202ec { char b[8]; };
void kc088202ec(K088202ec *) __asm__("FUN_0881f968");
void kd088202ec(K088202ec *) __asm__("FUN_0881f990");
int find088202ec(char *, K088202ec *) __asm__("FUN_0881ff38");
char *at088202ec(char *, int) __asm__("FUN_0881fc6c");
int use088202ec(char *, K088202ec *) __asm__("FUN_0881f9a8");
int other088202ec(char *, K088202ec *) __asm__("FUN_08820278");
void f088202ec(char *self) __asm__("FUN_088202ec");
void f088202ec(char *self)
{
    K088202ec k;
    kc088202ec(&k);
    int i = find088202ec(self, &k);
    if (i >= 0)
        use088202ec(at088202ec(self, i), &k);
    else
        other088202ec(self, &k);
    kd088202ec(&k);
}

struct K08823df8 { char b[8]; };
void kc08823df8(K08823df8 *) __asm__("FUN_0868a5a8");
void kd08823df8(K08823df8 *) __asm__("FUN_0868a5d8");
int find08823df8(char *, K08823df8 *) __asm__("FUN_0868b058");
char *at08823df8(char *, int) __asm__("FUN_0868ac7c");
int use08823df8(char *, K08823df8 *) __asm__("FUN_0868c070");
int other08823df8(char *, K08823df8 *) __asm__("FUN_0868c28c");
void f08823df8(char *self) __asm__("FUN_08823df8");
void f08823df8(char *self)
{
    K08823df8 k;
    kc08823df8(&k);
    int i = find08823df8(self, &k);
    if (i >= 0)
        use08823df8(at08823df8(self, i), &k);
    else
        other08823df8(self, &k);
    kd08823df8(&k);
}

struct K088a4ea8 { char b[8]; };
void kc088a4ea8(K088a4ea8 *) __asm__("FUN_088a20d4");
void kd088a4ea8(K088a4ea8 *) __asm__("FUN_088a20ea");
int find088a4ea8(char *, K088a4ea8 *) __asm__("FUN_088a3acc");
char *at088a4ea8(char *, int) __asm__("FUN_088a2544");
int use088a4ea8(char *, K088a4ea8 *) __asm__("FUN_088a2140");
int other088a4ea8(char *, K088a4ea8 *) __asm__("FUN_088a4e34");
void f088a4ea8(char *self) __asm__("FUN_088a4ea8");
void f088a4ea8(char *self)
{
    K088a4ea8 k;
    kc088a4ea8(&k);
    int i = find088a4ea8(self, &k);
    if (i >= 0)
        use088a4ea8(at088a4ea8(self, i), &k);
    else
        other088a4ea8(self, &k);
    kd088a4ea8(&k);
}
