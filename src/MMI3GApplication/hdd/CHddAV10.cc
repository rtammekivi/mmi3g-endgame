/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
void g06f7f0(char *self, int v) __asm__("FUN_0806f7f0");
void g30ab4(char *self, int *v) __asm__("FUN_08530ab4");

void f0853130c(char *self, char *req) __asm__("FUN_0853130c");
void f0853130c(char *self, char *req)
{
    int v;
    g06f7f0(self, *(int *)(req + 60));
    v = *(int *)(req + 52);
    g30ab4(self, &v);
    (*(void (**)(char *, char *, int *))(*(char **)self + 124 + 4))(self, req, &v);
}

void f085313a4(char *self, char *req) __asm__("FUN_085313a4");
void f085313a4(char *self, char *req)
{
    int v;
    g06f7f0(self, *(int *)(req + 12));
    v = *(int *)(req + 4);
    g30ab4(self, &v);
    (*(void (**)(char *, char *, int *))(*(char **)self + 64 + 60))(self, req, &v);
}
