/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
typedef unsigned char YY_CHAR;
typedef int yy_state_type;

extern yy_state_type yy_start __asm__("d_09a39518");
extern yy_state_type yy_state_buf[] __asm__("d_09ce5870");
extern yy_state_type *yy_state_ptr __asm__("d_09cf5878");
extern char *yytext __asm__("d_09ce585c");
extern char *yy_c_buf_p __asm__("d_09a39510");
extern const int yy_ec[] __asm__("d_095ce0d4");
extern const int yy_meta[] __asm__("d_095cdfa8");
extern const short yy_base[] __asm__("d_095ce4d4");
extern const short yy_def[] __asm__("d_095cdfe0");
extern const short yy_nxt[] __asm__("d_095cdf0a");
extern const short yy_chk[] __asm__("d_095ce036");

yy_state_type yy_get_previous_state() __asm__("FUN_086e2370");

yy_state_type yy_get_previous_state()
{
    yy_state_type yy_current_state;
    char *yy_cp;

    yy_current_state = yy_start;
    yy_state_ptr = yy_state_buf;
    *yy_state_ptr++ = yy_current_state;

    for (yy_cp = yytext; yy_cp < yy_c_buf_p; ++yy_cp) {
        YY_CHAR yy_c = (*yy_cp ? yy_ec[(unsigned)(unsigned char)*yy_cp] : 1);
        while (yy_chk[yy_base[yy_current_state] + yy_c] != yy_current_state) {
            yy_current_state = (int)yy_def[yy_current_state];
            if (yy_current_state >= 38)
                yy_c = yy_meta[(unsigned)yy_c];
        }
        yy_current_state = yy_nxt[yy_base[yy_current_state] + (unsigned)yy_c];
        *yy_state_ptr++ = yy_current_state;
    }

    return yy_current_state;
}
