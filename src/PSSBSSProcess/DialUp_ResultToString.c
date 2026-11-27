/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DialUpEnum {
    const char *name;
    int value;
};

const char *DialUp_ResultToString(int value) __asm__("FUN_08160c58");

extern const struct DialUpEnum dialup_results[] __asm__("d_08351b73+65");

const char *DialUp_ResultToString(int value)
{
    unsigned int i;

    for (i = 0; i < 6; i++)
        if (value == dialup_results[i].value)
            return dialup_results[i].name;
    return 0;
}
