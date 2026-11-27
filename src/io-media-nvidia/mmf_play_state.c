/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: MmResume=0x08086120 MmPause=0x08086000 */
struct mmf_play {
    void *mm;
    int x4;
    int state;
    int pad[4];
    int mode;
};

extern const char str_mmf[] __asm__("s_082a18d0");
extern const char msg_resuming[] __asm__("s_082a1bb0");
extern const char msg_pausing[] __asm__("s_082a1bbc");

void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");
int MmResume(void *mm);
int MmPause(void *mm);

unsigned mmf_play_state(struct mmf_play *p, unsigned req, unsigned flags) __asm__("FUN_08082c80");

unsigned mmf_play_state(struct mmf_play *p, unsigned req, unsigned flags)
{
    unsigned r = req;

    if (req <= 2)
        return r;
    switch (p->state) {
    case 1:
        if ((flags & 4) && req == 3) {
            r = 4;
            if (p->mm) {
                io_log(str_mmf, 6, msg_resuming);
                MmResume(p->mm);
            }
        }
        break;
    case 2:
        if ((flags & 5) && req == 3) {
            r = 4;
            if (p->mm) {
                io_log(str_mmf, 6, msg_resuming);
                MmResume(p->mm);
            }
        }
        break;
    case 3:
        if (p->mode == 4 && req == 3) {
            r = 4;
            if (p->mm) {
                io_log(str_mmf, 6, msg_resuming);
                MmResume(p->mm);
            }
        } else if (p->mode == 3 && req == 4) {
            r = 3;
            if (p->mm) {
                io_log(str_mmf, 6, msg_pausing);
                MmPause(p->mm);
            }
        }
    }
    return r;
}
