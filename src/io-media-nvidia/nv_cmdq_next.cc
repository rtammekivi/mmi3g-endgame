/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: strcpy=0x08044fb8 */
#include <list>
#include <string.h>

struct fsq_item {
    char name[256];
    int x100;
    int x104;
};

struct fsq_cb {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void started();
    virtual void closed();
    virtual void finished();
};

struct fsq_ctl {
    int x0;
    fsq_cb *cb;
    int x8;
    int state;
};

struct fsq_obj {
    virtual void m0();
    char pad[60];
    fsq_ctl ctl;
    std::list<fsq_item> items;
    char name[256];
    int x154;
    int x158;
};

int fsq_do_open(fsq_obj *o, const char *name, int a, int b) __asm__("FUN_081a1440");
int fsq_run_play(fsq_obj *o) __asm__("FUN_081a1980");
int fsq_run_3(fsq_obj *o) __asm__("FUN_081a1f80");

int fsq_do_rename(fsq_obj *o, const char *name) __asm__("FUN_081a1820");
int fsq_do_rename(fsq_obj *o, const char *name)
{
    o->x158 = 0;
    return fsq_do_open(o, name, 0, -1);
}

int fsq_do_close(fsq_obj *o) __asm__("FUN_081a1840");
int fsq_do_close(fsq_obj *o)
{
    o->x158 = 1;
    if (o->ctl.state == 5)
        o->ctl.cb->closed();
    return 0;
}

int fsq_run_2(fsq_obj *o) __asm__("FUN_081a1880");
int fsq_run_2(fsq_obj *o)
{
    if (o->ctl.state == 2)
        return fsq_run_3(o);
    return 0;
}

int fsq_next(fsq_obj *o) __asm__("FUN_081a18c0");
int fsq_next(fsq_obj *o)
{
    if (o->items.empty()) {
        o->ctl.state = 5;
        o->ctl.cb->finished();
        if (o->x158)
            o->ctl.cb->closed();
        return 0;
    }
    strcpy(o->name, o->items.front().name);
    o->x154 = o->items.front().x100;
    o->ctl.cb->started();
    return fsq_run_play(o);
}
