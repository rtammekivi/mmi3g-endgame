/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct pc_info {
    void *vt;
    void *owner;
    unsigned cur;
    unsigned short flags;
    char pad14[10];
    unsigned x24;
    char pad28[4];
    unsigned srch[10];

    unsigned mode() __asm__("FUN_0826c620");
    unsigned current() __asm__("FUN_0826c640");
    unsigned get24() __asm__("FUN_0826c660");
    unsigned *search() __asm__("FUN_0826c680");
};

unsigned pc_info::mode()
{
    return flags >> 14 & 3;
}

unsigned pc_info::current()
{
    return cur;
}

unsigned pc_info::get24()
{
    return x24;
}

unsigned *pc_info::search()
{
    return srch;
}
