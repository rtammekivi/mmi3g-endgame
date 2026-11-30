/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad004[0x104 - 0x004];
    int simReady;
    int phoneAvail;
    int avail;
    int btAvail;
    char pad114[0x170 - 0x114];
    char imei[0x20];
    char simId[0x20];
    char imsi[0x20];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int SMS_PhoneReadIMEI_Call(struct SMS *m, char *value) __asm__("FUN_080962e8");
int SMS_PhoneReadIMSI_Call(struct SMS *m, char *value) __asm__("FUN_080964f8");
int SMS_PhoneReadSIMID_Call(struct SMS *m, char *value) __asm__("FUN_08096708");
int SMS_GetControlMode(struct SMS *m) __asm__("FUN_080918e8");
int SMS_Availability_Event(struct SMS *m, int value) __asm__("FUN_080960e4");

extern const char msg_notOpen[] __asm__("s_082a81d0");
extern const char msg_availFailed[] __asm__("s_082a8200");

int sSMS_CheckAvailability(struct SMS *m, int btAvail, int simReady, int phoneAvail)
    __asm__("FUN_0809298c");

int sSMS_CheckAvailability(struct SMS *m, int btAvail, int simReady, int phoneAvail)
{
    int ret = 1;
    unsigned int state;
    int avail;

    if (m == 0)
        ret = 4;
    else {
        if (btAvail != m->btAvail)
            m->btAvail = btAvail;
        if (phoneAvail != m->phoneAvail) {
            if (phoneAvail == 0) {
                StarRec_PAL_memset(m->simId, 0, sizeof(m->simId));
                StarRec_PAL_memset(m->imsi, 0, sizeof(m->imsi));
            } else {
                state = 1;
                do {
                    if (SMS_GetControlMode(m) != 2) {
                        state = 0;
                        CDispatcher_SendError2Router(m->owner, msg_notOpen);
                    }
                    switch (state) {
                    case 1:
                        if (StarRec_PAL_strlen(m->imei) == 0)
                            SMS_PhoneReadIMEI_Call(m, m->imei);
                        state = 2;
                        break;
                    case 2:
                        if (StarRec_PAL_strlen(m->imsi) == 0)
                            SMS_PhoneReadIMSI_Call(m, m->imsi);
                        state = 3;
                        break;
                    case 3:
                        if (StarRec_PAL_strlen(m->simId) == 0)
                            SMS_PhoneReadSIMID_Call(m, m->simId);
                        state = 0;
                        break;
                    default:
                        state = 0;
                        break;
                    }
                } while (state != 0);
            }
            m->phoneAvail = phoneAvail;
        }
        if (simReady != m->simReady)
            m->simReady = simReady;
        if (btAvail == 1 && phoneAvail == 1) {
            if (simReady == 1)
                avail = 2;
            else
                avail = 1;
        } else
            avail = 0;
        if (avail != m->avail) {
            m->avail = avail;
            if (SMS_Availability_Event(m, avail) != 0)
                CDispatcher_SendError2Router(m->owner, msg_availFailed);
        }
    }
    return ret;
}
