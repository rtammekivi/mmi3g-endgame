/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void *newObj(int size) __asm__("FUN_0807e738");
void init089c8850(void *o, char *a, int b, int c) __asm__("FUN_089c8850");

void *make089c7f84(void *self, int *p) __asm__("FUN_089c7f84");
void *make089c7f84(void *self, int *p)
{
    void *o = newObj(60);
    if (o)
        init089c8850(o, (char *)p + 8, 0x202, *p);
    return o;
}
