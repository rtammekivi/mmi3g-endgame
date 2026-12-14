/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */

int udKey(const void *p) __asm__("FUN_087f2ea4");
int udMapFind(void *self, int key) __asm__("FUN_08c7c230");
int udMapInsert(void *self, int key, int value) __asm__("FUN_08c7c1bc");
int udMapValue(void *self, int node) __asm__("FUN_08c7c438");

int udMapRef(char *self, const void *key) __asm__("FUN_087f2eb4");
int udMapRef(char *self, const void *key)
{
    int (*conv)(const void *) = udKey;
    int r = udMapFind(self, conv(key));
    if (!r) {
        int y = conv(self + 44);
        r = udMapInsert(self, conv(key), y);
    }
    return udMapValue(self, r);
}

int udMapGet(char *self, const void *key) __asm__("FUN_087f32c8");
int udMapGet(char *self, const void *key)
{
    int r = udMapFind(self, udKey(key));
    if (r)
        return udMapValue(self, r);
    return (int)(self + 44);
}
