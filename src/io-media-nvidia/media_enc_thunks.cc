/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: FUN_080dffc0=0x080dffc0 */
int me_e12e0(char *p) __asm__("FUN_080e12e0");
int me_df560(char *p) __asm__("FUN_080df560");
int me_df5a0(char *p) __asm__("FUN_080df5a0");
int me_df620(char *p) __asm__("FUN_080df620");
int me_df680(char *p) __asm__("FUN_080df680");
int me_df6c0(char *p) __asm__("FUN_080df6c0");
int me_dff80(char *p) __asm__("FUN_080dff80");
int me_dffa0(char *p) __asm__("FUN_080dffa0");
int me_dffc0(char *p) __asm__("FUN_080dffc0");
int me_dffe0(char *p) __asm__("FUN_080dffe0");
int me_e0000(char *p) __asm__("FUN_080e0000");
int me_e0020(char *p) __asm__("FUN_080e0020");
int me_e0040(char *p) __asm__("FUN_080e0040");

int t_080e0060(char *p) __asm__("FUN_080e0060");
int t_080e0060(char *p)
{
    return me_e12e0(p + 8);
}

int t_080e0080(char *p) __asm__("FUN_080e0080");
int t_080e0080(char *p)
{
    return me_df560(p - 8);
}

int t_080e00a0(char *p) __asm__("FUN_080e00a0");
int t_080e00a0(char *p)
{
    return me_df5a0(p - 8);
}

int t_080e00c0(char *p) __asm__("FUN_080e00c0");
int t_080e00c0(char *p)
{
    return me_df620(p - 8);
}

int t_080e00e0(char *p) __asm__("FUN_080e00e0");
int t_080e00e0(char *p)
{
    return me_df680(p - 8);
}

int t_080e0100(char *p) __asm__("FUN_080e0100");
int t_080e0100(char *p)
{
    return me_df6c0(p - 8);
}

int t_080e0120(char *p) __asm__("FUN_080e0120");
int t_080e0120(char *p)
{
    return me_dff80(p - 8);
}

int t_080e0140(char *p) __asm__("FUN_080e0140");
int t_080e0140(char *p)
{
    return me_dffa0(p - 8);
}

int t_080e0160(char *p) __asm__("FUN_080e0160");
int t_080e0160(char *p)
{
    return me_dffc0(p - 8);
}

int t_080e0180(char *p) __asm__("FUN_080e0180");
int t_080e0180(char *p)
{
    return me_dffe0(p - 200);
}

int t_080e01a0(char *p) __asm__("FUN_080e01a0");
int t_080e01a0(char *p)
{
    return me_e0000(p - 200);
}

int t_080e01c0(char *p) __asm__("FUN_080e01c0");
int t_080e01c0(char *p)
{
    return me_e0020(p - 200);
}

int t_080e01e0(char *p) __asm__("FUN_080e01e0");
int t_080e01e0(char *p)
{
    return me_e0040(p - 204);
}

int t_080e0200(char *p) __asm__("FUN_080e0200");
int t_080e0200(char *p)
{
    return t_080e0060(p - 8);
}
