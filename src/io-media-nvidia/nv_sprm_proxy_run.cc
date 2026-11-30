/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZN8sp_proxyD1Ev, FUN_08266d00");

struct sr_title;

struct sp_proxy {
    char d[0x9dc];
    sp_proxy(sr_title *o);
    ~sp_proxy() throw();
    int exec(unsigned char *cmd, unsigned *line) __asm__("FUN_082623e0");
};

struct sr_cmds {
    unsigned n;
    unsigned char (*cmd)[8];

    int run(sr_title *o) __asm__("FUN_08266940");
    int run_one(sr_title *o, unsigned i) __asm__("FUN_08266ae0");
};

int sr_cmds::run(sr_title *const o)
{
    unsigned line = 1;
    sp_proxy px(o);
    while (line <= n) {
        int r = px.exec(cmd[line - 1], &line);
        if (r == 3)
            break;
        if (r != 0)
            return r;
        line++;
    }
    return 0;
}

int sr_cmds::run_one(sr_title *const o, unsigned i)
{
    unsigned line = 1;
    sp_proxy px(o);
    return px.exec(cmd[i], &line);
}
