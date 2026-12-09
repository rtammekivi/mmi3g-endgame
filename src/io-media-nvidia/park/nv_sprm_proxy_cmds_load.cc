/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-loop-optimize -fno-strict-aliasing */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZTIi, d_082a9f28");

struct pg_stream {
    virtual void v0();
    virtual void v1();
    virtual void read(void *p, unsigned n);
};

struct pg_cmds {
    unsigned n;
    unsigned char (*cmd)[8];

    void load(pg_stream *s, unsigned char (*p)[8], unsigned n) throw(int) __asm__("FUN_08266840");
};

void pg_cmds::load(pg_stream *s, unsigned char (*p)[8], unsigned n) throw(int)
{
    cmd = p;
    this->n = n;
    for (unsigned i = 0; i < n; i++)
        s->read(cmd[i], 8);
}
