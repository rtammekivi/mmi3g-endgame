typedef struct {
    char p[32];
    int type, f36;
    short h40;
} PEntry;

extern PEntry g_params[] __asm__("d_0003b2a0");
extern unsigned table_lookup(int i);

typedef struct {
    char p[26];
    short h26, h28, h30;
} LevelState;

int get_level_param(const LevelState *state, const int idx, unsigned *size, short *const buf)
{
    int ret = 0;
    const PEntry *const entry = &g_params[idx];
    const int type = entry->type;
    const int count = entry->h40;

    if (state == 0)
        ret = 0x102;
    else if (size == 0)
        ret = 0x101;
    else {
        const unsigned have = *size;
        const int unit = entry->f36;
        const unsigned need = count * table_lookup(unit);

        *size = need;
        if (buf == 0)
            ret = 0x119a;
        else if (need > have)
            ret = 0x10e;
    }
    if (ret == 0)
        switch (type) {
        case 0x6201:
            *buf = state->h30;
            break;
        case 0x6200:
            *buf = state->h28;
            break;
        case 0x6000:
            *buf = state->h26;
            break;
        default:
            ret = 0x10b;
        }
    return ret;
}
