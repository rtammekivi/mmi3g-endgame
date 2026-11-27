/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct Sermux {
    char pad0[0x1c];
    int version;
};

void Sermux_SetVersion(struct Sermux *m, int version) __asm__("FUN_0815e65a");

void Sermux_SetVersion(struct Sermux *m, int version)
{
    m->version = version;
}
