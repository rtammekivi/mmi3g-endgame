/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: FUN_08295080=0x08295080 __fpscr_values=0x0837a6b4 */
__asm__(".set __floatdisf, FUN_08295080");
struct fk_clock {
    virtual void c0();
    virtual void c1();
    virtual long long now();
};

struct fk_player;

int fk_player_pos(fk_player *p, long long *pos) __asm__("FUN_08226660");

struct fk_src {
    char pad[172];
    fk_clock *clock;
    char pad2[68];
    fk_player *player;
    void *listener;
    int id;
    int started;
    union { long long last_time; int last_time_i; };
    char pad3[8];
    long long last_pos;
    double max_drift;
};

void fk_rate_probe(fk_src *s) __asm__("FUN_08178f40");

void fk_rate_probe(fk_src *s)
{
    long long pos;
    long long now = s->clock->now();
    if (!s->player)
        return;
    if (s->last_pos == 0 || s->last_time == 0) {
        s->last_time = now;
        fk_player_pos(s->player, &pos);
        s->last_pos = pos;
    }
    unsigned long long delta = now - s->last_time;
    if (delta > 5400000) {
        fk_player_pos(s->player, &pos);
        long long t = pos;
        long long d = t - s->last_pos - delta;
        if (d > 900) {
            double v = (float)d / (float)delta;
            v = (float)(int)(v * 10000.0);
            if (v > s->max_drift)
                s->max_drift = v;
        }
        s->last_time = now;
        s->last_pos = t;
    }
}
