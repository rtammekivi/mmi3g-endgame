/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssHspgwEntry {
    int f0;
    int f4;
    int id;
};

int BssHspgw_GetEntryId(void *inst, struct BssHspgwEntry *entry, int *id) __asm__("FUN_081b7c30");

int BssHspgw_GetEntryId(void *inst, struct BssHspgwEntry *entry, int *id)
{
    if (id)
        *id = entry->id;
    return 0;
}
