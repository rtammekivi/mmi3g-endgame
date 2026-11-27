/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: _Znwj=0x08045c60 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct gv_vec;

struct gv_entry {
    char pad[12];
    gv_entry(gv_vec *v, void *b);
};

__asm__(".set _ZN8gv_entryC1EP6gv_vecPv, FUN_0822f1e0");

gv_entry *gv_entry_create(gv_vec *v, void *b) __asm__("FUN_0822f0c0");
gv_entry *gv_entry_create(gv_vec *v, void *b)
{
    return new gv_entry(v, b);
}
