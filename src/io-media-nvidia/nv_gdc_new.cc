/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znwj=0x08045c60 _ZdlPv=0x08045420 */

struct he_gdc {
    he_gdc();
    char pad[156];
    void *mem;
    char rest[0x35c - 160];
};

he_gdc *he_gdc_new(void *mem) __asm__("FUN_082523e0");
he_gdc *he_gdc_new(void *mem)
{
    he_gdc *g = new he_gdc;
    g->mem = mem;
    return g;
}

__asm__(".set _ZN6he_gdcC1Ev, FUN_08252760");
