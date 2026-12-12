/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaRm {
    void *owner;
    char pad4[0x264 - 4];
    int position;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
int MediaRm_ResMgr_StatusChange(struct MediaRm *m, int status) __asm__("FUN_081ffd38");
unsigned int StarRec_PAL_GetTickCount(void) __asm__("FUN_080490bc");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08048658");
int time(int *t) __asm__("FUN_08048310");
void a2dp_dbg_write(const char *line, int n);

static struct {
    unsigned int tick;
    int pos;
    int valid;
    unsigned int drop_tick;
    int drop_pos;
    int dropped;
    unsigned int trk_tick;
    int trk_valid;
} pj;

int a2dp_track_flush(int duration, int position, int *ref)
{
    unsigned int now = StarRec_PAL_GetTickCount();
    int r = pj.dropped && now - pj.drop_tick < 3000 ? pj.drop_pos : position;
    int flush = duration > 0 && r >= 0 && duration - r > 3000;

    if (pj.trk_valid && now - pj.trk_tick < 1500)
        flush = 0;
    pj.trk_tick = now;
    pj.trk_valid = 1;
    pj.valid = 0;
    pj.dropped = 0;
    *ref = r;
    return flush;
}

static int a2dp_pos_jump(int pos)
{
    unsigned int now = StarRec_PAL_GetTickCount();
    int elapsed = now - pj.tick;
    int jump = 0;
    char line[80];

    if (!pj.valid || pos < 0 || pj.pos < 0)
        ;
    else if (pos < 1000 && pos < pj.pos) {
        pj.dropped = 1;
        pj.drop_pos = pj.pos;
        pj.drop_tick = now;
        jump = 2;
    } else if (pj.trk_valid && now - pj.trk_tick < 3000)
        ;
    else if (pos > pj.pos + elapsed + 2000 || pos < pj.pos - 2000)
        jump = 1;
    a2dp_dbg_write(line, sprintf(line, "t=%d pos %d %d %d %d\n", time(0), pos, pj.valid ? pos - pj.pos : 0,
                                 pj.valid ? elapsed : 0, jump));
    pj.pos = pos;
    pj.tick = now;
    pj.valid = 1;
    return jump == 1;
}

extern const char msg_noEvnt[] __asm__("s_0838f38c");
extern const char str_position[] __asm__("s_0838f3d4");
extern const char msg_position[] __asm__("s_0838f3e0");
extern const char msg_statusFailed[] __asm__("s_0838f440");

int sMediaRm_EvntMediaPositionChange(void *p, void *ev) __asm__("FUN_08200538");

int sMediaRm_EvntMediaPositionChange(void *p, void *ev)
{
    struct MediaRm *m = p;
    int ret = 0;
    int *pos = 0;
    int status = 32;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (GCFStruct_GetInteger(ev, str_position, &pos) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_position);
    } else {
        m->position = *pos;
        if (a2dp_pos_jump(*pos))
            status |= 512;
    }
    if (MediaRm_ResMgr_StatusChange(m, status) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_statusFailed);
    }
    return ret;
}
