/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znwj=0x08045c60 _ZdlPv=0x08045420 */

struct hdcr_dec {
    hdcr_dec();
    char d[0x7e18];
};

hdcr_dec *hdcr_create(void) __asm__("FUN_081cd3c0");
hdcr_dec *hdcr_create(void)
{
    return new hdcr_dec;
}

__asm__(".set _ZN8hdcr_decC1Ev, FUN_081cd8c0");
