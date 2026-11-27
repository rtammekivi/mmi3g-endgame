/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fk_listener {
    virtual void l0();
    virtual void l1();
    virtual void l2();
    virtual void l3();
    virtual void notify(int id, int ev);
};

struct fk_player;

static inline void fk_fire(fk_listener *l, int id, int ev)
{
    if (l && id != -1)
        l->notify(id, ev);
}

struct fk_src {
    char pad[0xf4];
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

int fk_player_b(fk_player *p, void *a) __asm__("FUN_082262a0");
int fk_player_c(fk_player *p, void *a) __asm__("FUN_08226660");
void fk_player_d(fk_player *p) __asm__("FUN_08226360");

int fk_src_b(fk_src *s, void *a) __asm__("FUN_08179dc0");
int fk_src_c(fk_src *s, void *a) __asm__("FUN_08179e40");
int fk_src_d(fk_src *s) __asm__("FUN_08179ea0");

int fk_src_b(fk_src *s, void *a)
{
    s->notify(2);
    s->started = 0;
    if (__builtin_expect(s->player == 0, 0))
        return 0x8000000a;
    return fk_player_b(s->player, a);
}

int fk_src_c(fk_src *s, void *a)
{
    s->notify(7);
    if (__builtin_expect(s->player == 0, 0))
        return 0x8000000a;
    return fk_player_c(s->player, a);
}

int fk_src_d(fk_src *s)
{
    s->notify(3);
    if (!s->started) {
        s->started = 1;
        if (s->player)
            fk_player_d(s->player);
    }
    return 0;
}
