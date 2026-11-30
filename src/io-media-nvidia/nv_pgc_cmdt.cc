/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZTIi, d_082a9f28");

struct pt_stream {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned char byte();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void skip(int n);
};

struct pt_cmds {
    unsigned n;
    unsigned char (*cmd)[8];

    void load(pt_stream *s, unsigned char (*p)[8], unsigned n) throw(int) __asm__("FUN_08266840");
};

struct pt_cmdt {
    unsigned char n_pre;
    unsigned char n_post;
    unsigned char n_cell;
    pt_cmds pre;
    pt_cmds post;
    pt_cmds cell;
    unsigned char cmd[1][8];

    void load(pt_stream *s) throw(int) __asm__("FUN_0826bc80");
};

void pt_cmdt::load(pt_stream *const s) throw(int)
{
    n_pre = s->byte();
    n_post = s->byte();
    n_cell = s->byte();
    s->skip(2);
    pre.load(s, cmd, n_pre);
    post.load(s, cmd + n_pre, n_post);
    cell.load(s, cmd + (n_pre + n_post), n_cell);
}
