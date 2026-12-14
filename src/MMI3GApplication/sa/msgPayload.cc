/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

char *create0914f030(void *self, int kind) __asm__("FUN_0914ead0");
void post0914f030(void *self, char *m) __asm__("FUN_08093164");
void f0914f030(void *self, const int *p1) __asm__("FUN_0914f030");
void f0914f030(void *self, const int *p1)
{
    char *m = create0914f030(self, 24);
    char *q = m + 56;
    *(int *)(q + 64) = *p1;
    post0914f030(self, m);
}

char *create0917e798(void *self, int kind) __asm__("FUN_0917e3e4");
void post0917e798(void *self, char *m) __asm__("FUN_08093164");
void f0917e798(void *self, const int *p1) __asm__("FUN_0917e798");
void f0917e798(void *self, const int *p1)
{
    char *m = create0917e798(self, 13);
    char *q = m + 56;
    *(int *)(q + 64) = *p1;
    post0917e798(self, m);
}

char *create091c1234(void *self, int kind) __asm__("FUN_091c0fd4");
void f091c1234(void *self, const int *a, const int *p) __asm__("FUN_091c1234");
void f091c1234(void *self, const int *a, const int *p)
{
    char *m = create091c1234(self, 9);
    char *q = m + 56;
    *(int *)(q + 16) = *a;
    *(int *)(q + 64) = *p;
    post0914f030(self, m);
}
