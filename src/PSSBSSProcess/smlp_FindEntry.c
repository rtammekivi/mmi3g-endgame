/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlp_entry {
    int key;
    void *value;
};

extern struct smlp_entry smlp_table[] __asm__("d_0839fbf8");

void *smlp_FindEntry(int key) __asm__("FUN_080b1e18");

void *smlp_FindEntry(int key)
{
    int i;

    for (i = 0; smlp_table[i].key != 0; i++)
        if (key == smlp_table[i].key)
            return smlp_table[i].value;
    return 0;
}
