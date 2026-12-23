typedef struct {
    char p[32];
    int type, f36;
    short h40;
} PEntry;

extern const PEntry g_params[] __asm__("d_0003b2a0");
extern unsigned table_lookup(int i);

typedef struct {
    char p[26];
    short h26, h28, h30, h32, h34;
} LevelState;

#define CLAMP(v, h) ((v) >= 0 ? ((v) > (h) ? (h) : (v)) : 0)

int set_level_param(LevelState *state, const int index, const int size, const short *const buf)
{
    int ret = 0;
    const int count = g_params[index].h40;
    short limited;

    if (state == 0)
        ret = 0x102;
    else if (buf == 0)
        ret = 0x101;
    else if (size != count * table_lookup(g_params[index].f36))
        ret = 0x10e;
    else
        switch (g_params[index].type) {
        case 0x6201: {
            const short v = *buf;

            limited = CLAMP(v, 30);
            if (v == limited)
                state->h30 = v;
            else
                ret = 0x10f;
            break;
        }
        case 0x6200: {
            short v = *buf;
            const int u = v;
            const short clamped = CLAMP(u, 100);

            if (v == clamped)
                state->h28 = v;
            else
                ret = 0x10f;
            break;
        }
        case 0x6000: {
            const short *p = buf;
            short v = *p;

            v = CLAMP(v, 100);
            if (*p == v) {
                int level;

                state->h26 = v;
                if (v <= 50)
                    level = (v * state->h34 + 25) / 50;
                else
                    level = ((state->h34 + state->h34) * (v - 50) + 25) / 50 + state->h34;
                state->h30 = CLAMP(level, 100);
                level = (v * state->h32 + 25) / 50;
                state->h28 = CLAMP(level, 200);
            } else
                ret = 0x10f;
            break;
        }
        default:
            ret = 0x10b;
        }
    return ret;
}
