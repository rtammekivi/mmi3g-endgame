/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

struct SpellOwner {
    int f0[219];
    struct SpellTables *tables;
};

struct SpellTables {
    int f0;
    struct SpellOwner *owner;
    int f8[2];
    void *f16;
    void *f20;
    void *f24;
    void *f28;
    void *f32;
    void *f36;
    int f40[7];
    void *f68;
    void *f72;
    void *f76;
    void *f80;
    int f84[2];
    void *f92;
    void *f96;
    void *f100;
    void *f104;
    void *f108;
    void *f112;
    void *f116;
    void *f120;
    int f124[2];
    void *f132;
    void *f136;
    void *f140;
    void *f144;
    void *f148;
};

int SpellTables_Free(struct SpellTables *tables) __asm__("FUN_080d97a8");

int SpellTables_Free(struct SpellTables *tables)
{
    if (tables == 0)
        return 1;
    if (tables->owner != 0)
        tables->owner->tables = 0;
    LIST_FREE(tables->f140);
    LIST_FREE(tables->f136);
    LIST_FREE(tables->f132);
    LIST_FREE(tables->f148);
    LIST_FREE(tables->f144);
    LIST_FREE(tables->f16);
    LIST_FREE(tables->f20);
    LIST_FREE(tables->f24);
    LIST_FREE(tables->f32);
    LIST_FREE(tables->f36);
    LIST_FREE(tables->f28);
    LIST_FREE(tables->f68);
    LIST_FREE(tables->f72);
    LIST_FREE(tables->f76);
    LIST_FREE(tables->f80);
    LIST_FREE(tables->f92);
    LIST_FREE(tables->f96);
    LIST_FREE(tables->f100);
    LIST_FREE(tables->f104);
    LIST_FREE(tables->f108);
    LIST_FREE(tables->f112);
    LIST_FREE(tables->f116);
    LIST_FREE(tables->f120);
    internStarRec_PAL_free(tables);
    return 0;
}
