/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct K088a3be0 { char b[8]; };
void kc088a3be0(K088a3be0 *, int, int *) __asm__("FUN_088a20b0");
int find088a3be0(char *, K088a3be0 *) __asm__("FUN_088a3b88");
void kd088a3be0(K088a3be0 *) __asm__("FUN_088a20c6");
int f088a3be0(char *self, int key) __asm__("FUN_088a3be0");
int f088a3be0(char *self, int key)
{
    int z = 0;
    K088a3be0 t;
    kc088a3be0(&t, key, &z);
    int r = find088a3be0(self, &t);
    kd088a3be0(&t);
    return r;
}

struct K088ddb14 { char b[8]; };
void kc088ddb14(K088ddb14 *, int, int *) __asm__("FUN_088dd284");
int find088ddb14(char *, K088ddb14 *) __asm__("FUN_088ddabc");
void kd088ddb14(K088ddb14 *) __asm__("FUN_088dd29a");
int f088ddb14(char *self, int key) __asm__("FUN_088ddb14");
int f088ddb14(char *self, int key)
{
    int z = 0;
    K088ddb14 t;
    kc088ddb14(&t, key, &z);
    int r = find088ddb14(self, &t);
    kd088ddb14(&t);
    return r;
}

struct K088defec { char b[8]; };
void kc088defec(K088defec *, int, int *) __asm__("FUN_088deb48");
int find088defec(char *, K088defec *) __asm__("FUN_088def94");
void kd088defec(K088defec *) __asm__("FUN_088deb5e");
int f088defec(char *self, int key) __asm__("FUN_088defec");
int f088defec(char *self, int key)
{
    int z = 0;
    K088defec t;
    kc088defec(&t, key, &z);
    int r = find088defec(self, &t);
    kd088defec(&t);
    return r;
}

struct K08965930 { char b[8]; };
void kc08965930(K08965930 *, int, int *) __asm__("FUN_08962e90");
int find08965930(char *, K08965930 *) __asm__("FUN_089658d8");
void kd08965930(K08965930 *) __asm__("FUN_08962ea6");
int f08965930(char *self, int key) __asm__("FUN_08965930");
int f08965930(char *self, int key)
{
    int z = 0;
    K08965930 t;
    kc08965930(&t, key, &z);
    int r = find08965930(self, &t);
    kd08965930(&t);
    return r;
}
