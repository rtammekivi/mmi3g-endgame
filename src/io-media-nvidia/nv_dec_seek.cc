/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZTIi, d_082a9f28");

struct gh_Stream {
    void seek(int a, unsigned long long pos) __asm__("FUN_08182ac0");
};

struct gh_Dec {
    char pad[0x167c0];
    gh_Stream s;
    gh_Stream *seek_sector(int a, unsigned sec) throw(int) __asm__("FUN_081fb360");
    gh_Stream *seek_pos(int a, unsigned sec, unsigned off) throw(int) __asm__("FUN_081fb460");
};

gh_Stream *gh_Dec::seek_sector(int a, unsigned sec) throw(int)
{
    s.seek(a, sec << 11);
    return &s;
}

gh_Stream *gh_Dec::seek_pos(int a, unsigned sec, unsigned off) throw(int)
{
    s.seek(a, (unsigned long long)sec * 0x800 + off);
    return &s;
}
