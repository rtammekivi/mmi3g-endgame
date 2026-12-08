/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:      _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int lbf0868b058(char *, int *) __asm__("FUN_0868b004");
char *at0868b058(char *, int) __asm__("FUN_0868ac7c");
int cmp0868b058(char *, char *, int *) __asm__("FUN_0868af7c");
int f0868b058(char *self, int *key) __asm__("FUN_0868b058");
int f0868b058(char *self, int *key)
{
    int i = lbf0868b058(self, key);
    if (i >= *(int *)self || cmp0868b058(self + 24, at0868b058(self, i), key))
        i = -1;
    return i;
}

int lbf086ec7b0(char *, int *) __asm__("FUN_086ec75c");
char *at086ec7b0(char *, int) __asm__("FUN_086ec64c");
int cmp086ec7b0(char *, char *, int *) __asm__("FUN_086ec6d4");
int f086ec7b0(char *self, int *key) __asm__("FUN_086ec7b0");
int f086ec7b0(char *self, int *key)
{
    int i = lbf086ec7b0(self, key);
    if (i >= *(int *)self || cmp086ec7b0(self + 32, at086ec7b0(self, i), key))
        i = -1;
    return i;
}

int lbf086f3064(char *, int *) __asm__("FUN_086f3010");
char *at086f3064(char *, int) __asm__("FUN_086f26fc");
int cmp086f3064(char *, char *, int *) __asm__("FUN_086f2e68");
int f086f3064(char *self, int *key) __asm__("FUN_086f3064");
int f086f3064(char *self, int *key)
{
    int i = lbf086f3064(self, key);
    if (i >= *(int *)self || cmp086f3064(self + 28, at086f3064(self, i), key))
        i = -1;
    return i;
}

int lbf086fa690(char *, int *) __asm__("FUN_086fa650");
char *at086fa690(char *, int) __asm__("FUN_0806c590");
int cmp086fa690(char *, char *, int *) __asm__("FUN_08305d20");
int f086fa690(char *self, int *key) __asm__("FUN_086fa690");
int f086fa690(char *self, int *key)
{
    int i = lbf086fa690(self, key);
    if (i >= *(int *)self || cmp086fa690(self + 20, at086fa690(self, i), key))
        i = -1;
    return i;
}

int lbf086fe168(char *, int *) __asm__("FUN_086fe114");
char *at086fe168(char *, int) __asm__("FUN_086fa014");
int cmp086fe168(char *, char *, int *) __asm__("FUN_086fde70");
int f086fe168(char *self, int *key) __asm__("FUN_086fe168");
int f086fe168(char *self, int *key)
{
    int i = lbf086fe168(self, key);
    if (i >= *(int *)self || cmp086fe168(self + 40, at086fe168(self, i), key))
        i = -1;
    return i;
}
