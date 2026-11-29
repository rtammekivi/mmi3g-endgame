/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OAItem {
    int f0;
    int f4;
    int f8;
    int fc;
    void *name;
};

void StarRec_PAL_free(void *p) __asm__("FUN_08047b30");

struct OAItem *ObjectAccessCore_FreeName(struct OAItem *it) __asm__("FUN_08079480");

struct OAItem *ObjectAccessCore_FreeName(struct OAItem *it)
{
    if (it != 0 && it->name != 0) {
        StarRec_PAL_free(it->name);
        it->name = 0;
    }
    return it;
}
