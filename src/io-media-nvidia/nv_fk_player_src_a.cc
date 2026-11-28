/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fk_listener {
    virtual void l0();
    virtual void l1();
    virtual void l2();
    virtual void l3();
    virtual int notify(int id, int ev);
};

struct fk_player;

struct fk_src;
int fk_base_rate(fk_src *s, void *a) __asm__("FUN_080b3840");
int fk_base_flush(fk_src *s) __asm__("FUN_080b3560");
int fk_base_b(fk_src *s, void *a) __asm__("FUN_080b2d00");
int fk_player_rate(fk_player *p, void *a) __asm__("FUN_082264e0");
int fk_player_stop(fk_player *p) __asm__("FUN_08226720");

struct fk_src {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void start();
    char pad[0xf0];
    fk_player *player;
    fk_listener *listener;
    int id;
    int started;
    void notify(int ev)
    {
        if (listener && id != -1)
            listener->notify(id, ev);
    }
};

int fk_src_rate(fk_src *s, void *a) __asm__("FUN_08179940");
int fk_src_stop(fk_src *s) __asm__("FUN_081799c0");
int fk_src_a80(fk_src *s, void *a) __asm__("FUN_08179a80");

int fk_src_rate(fk_src *s, void *a)
{
    s->notify(5);
    int r = fk_base_rate(s, a);
    if (__builtin_expect(r, 0))
        return r;
    if (__builtin_expect(s->player != 0, 1))
        return fk_player_rate(s->player, a);
    return 0x8000000a;
}

int fk_src_stop(fk_src *s)
{
    s->notify(8);
    int r = fk_base_flush(s);
    if (__builtin_expect(r, 1))
        return r;
    if (__builtin_expect(!s->started, 0))
        s->start();
    if (s->player)
        fk_player_stop(s->player);
    return 0x8000000a;
}

int fk_src_a80(fk_src *s, void *a)
{
    s->notify(0);
    return fk_base_b(s, a);
}
