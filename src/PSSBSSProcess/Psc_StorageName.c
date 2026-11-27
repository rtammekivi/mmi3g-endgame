/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern const char s_empty[] __asm__("d_083576b5+3");
extern const char s_sm[] __asm__("d_083578e6+2");
extern const char s_me[] __asm__("d_083578e6+6");
extern const char s_ld[] __asm__("d_083578e6+10");
extern const char s_dc[] __asm__("d_083578e6+14");
extern const char s_mc[] __asm__("d_083578e6+18");
extern const char s_rc[] __asm__("d_083578e6+22");

const char *Psc_StorageName(unsigned int storage) __asm__("FUN_08180794");

const char *Psc_StorageName(unsigned int storage)
{
    const char *name = s_empty;

    switch (storage) {
        case 0:
            name = s_sm;
            break;
        case 1:
            name = s_me;
            break;
        case 2:
            name = s_ld;
            break;
        case 3:
            name = s_dc;
            break;
        case 4:
            name = s_mc;
            break;
        case 5:
            name = s_rc;
            break;
    }
    return name;
}
