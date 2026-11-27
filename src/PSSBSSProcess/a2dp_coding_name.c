/* asmtree-cflags: -Os -fdelayed-branch -fno-reorder-blocks -fno-strict-aliasing -fno-gcse */
extern const char str_decoded[] __asm__("s_0837e62c");
extern const char str_coded[] __asm__("s_0837e634");

const char *a2dp_coding_name(int decoded) __asm__("FUN_081cca90");

const char *a2dp_coding_name(int decoded)
{
    return decoded == 1 ? str_decoded : str_coded;
}
