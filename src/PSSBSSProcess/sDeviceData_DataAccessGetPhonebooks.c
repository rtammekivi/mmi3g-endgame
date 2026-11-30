/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[0xa4 - 4];
    char model[0x460 - 0xa4];
    char pbSyncml[0x494 - 0x460];
    char pbPbap[0x4c8 - 0x494];
    char pbPbftp[0x4fc - 0x4c8];
    char pbFbus[0x530 - 0x4fc];
    char pbFbusl2c[0x564 - 0x530];
    char pbIrmc[4];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int DD_DAGetPhonebookInfo_Call(struct DD *m, void *pPhoneModelData, const char *pService, void *pPhonebooks,
                               unsigned *pDataAccessResult) __asm__("FUN_08086a30");

extern const char s_irmc[] __asm__("s_08288978");
extern const char s_fbus[] __asm__("s_0828898c");
extern const char s_fbusl2c[] __asm__("s_082889a0");
extern const char s_pbap[] __asm__("s_082889b8");
extern const char s_syncml[] __asm__("s_082889cc");
extern const char s_pbftp[] __asm__("s_082889e0");
extern const char msg_badService[] __asm__("s_082889f4");
extern const char msg_callFailed[] __asm__("s_08288a54");

int sDeviceData_DataAccessGetPhonebooks(struct DD *m, int service) __asm__("FUN_0807bbc4");

int sDeviceData_DataAccessGetPhonebooks(struct DD *m, int service)
{
    void *pb = 0;
    const char *name = 0;
    int ret = 1;
    unsigned result = 1;

    if (m == 0)
        ret = 5;
    else {
        switch (service) {
        case 3:
            name = s_irmc;
            pb = m->pbIrmc;
            break;
        case 4:
            name = s_fbus;
            pb = m->pbFbus;
            break;
        case 5:
            name = s_fbusl2c;
            pb = m->pbFbusl2c;
            break;
        case 6:
        case 7:
            name = s_pbap;
            pb = m->pbPbap;
            break;
        case 8:
            name = s_syncml;
            pb = m->pbSyncml;
            break;
        case 9:
            name = s_pbftp;
            pb = m->pbPbftp;
            break;
        default:
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_badService);
        }
        if (ret == 1) {
            if (DD_DAGetPhonebookInfo_Call(m, m->model, name, pb, &result) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_callFailed);
            } else {
                switch (result) {
                case 1:
                    break;
                case 2:
                    ret = 2;
                    break;
                case 3:
                    ret = 2;
                    break;
                default:
                    ret = 5;
                }
            }
        }
    }
    return ret;
}
