/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    char pad0[32];
    void *processSema;
    int wakeup;
    int quit;
    char pad2c[0x160 - 0x2c];
    unsigned int cycleTime;
};

int StarRec_PAL_SemaWait(void *sema) __asm__("FUN_08047dd0");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
int sDataAccess_ProtocolProcess(struct DataAccess *self) __asm__("FUN_08062b94");
int sDataAccess_ProcessThread(void *arg) __asm__("FUN_0806253c");

int sDataAccess_ProcessThread(void *arg)
{
    int ret = 1;
    unsigned int cycle;
    struct DataAccess *self;

    if (arg != 0) {
        self = arg;
        do {
            StarRec_PAL_SemaWait(self->processSema);
            cycle = self->cycleTime;
            self->wakeup = 0;
            do {
                ret = sDataAccess_ProtocolProcess(self);
                if (ret != 0)
                    break;
                StarRec_PAL_msleep(cycle);
            } while (self->wakeup == 0 && self->quit == 0);
        } while (self->quit == 0);
    }
    return ret;
}
