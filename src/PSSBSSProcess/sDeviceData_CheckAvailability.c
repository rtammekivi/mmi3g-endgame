/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad04[0x74 - 0x04];
    int simReady;
    int phoneAvail;
    int avail;
    int btAvail;
    int devAvail;
    char pad88[0xf0 - 0x88];
    char imei[0x40];
    char simId[0x40];
    char imsi[0x40];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int DD_PhoneReadIMEI_Call(struct DD *m, char *value) __asm__("FUN_080875bc");
int DD_PhoneReadIMSI_Call(struct DD *m, char *value) __asm__("FUN_080877d0");
int DD_PhoneReadSIMID_Call(struct DD *m, char *value) __asm__("FUN_080879e4");
int DD_Availability_EventV2(struct DD *m, int value) __asm__("FUN_08084b54");

extern const char msg_availFailed[] __asm__("s_08288ff4");

int sDeviceData_CheckAvailability(struct DD *m, int btAvail, int devAvail, int simReady, int phoneAvail)
    __asm__("FUN_0807c114");

int sDeviceData_CheckAvailability(struct DD *m, int btAvail, int devAvail, int simReady, int phoneAvail)
{
    int ret = 1;
    unsigned int state;
    int avail;

    if (m == 0)
        ret = 4;
    else {
        if (btAvail != m->btAvail)
            m->btAvail = btAvail;
        if (devAvail != m->devAvail)
            m->devAvail = devAvail;
        if (phoneAvail != m->phoneAvail) {
            if (phoneAvail == 0) {
                StarRec_PAL_memset(m->simId, 0, sizeof(m->simId));
                StarRec_PAL_memset(m->imsi, 0, sizeof(m->imsi));
            } else {
                state = 1;
                do {
                    switch (state) {
                    case 1:
                        if (StarRec_PAL_strlen(m->imei) == 0)
                            DD_PhoneReadIMEI_Call(m, m->imei);
                        state = 2;
                        break;
                    case 2:
                        if (StarRec_PAL_strlen(m->imsi) == 0)
                            DD_PhoneReadIMSI_Call(m, m->imsi);
                        state = 3;
                        break;
                    case 3:
                        if (StarRec_PAL_strlen(m->simId) == 0)
                            DD_PhoneReadSIMID_Call(m, m->simId);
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
        if (btAvail == 1 && devAvail == 1 && phoneAvail == 1) {
            if (simReady == 1)
                avail = 2;
            else
                avail = 1;
        } else
            avail = 0;
        if (avail != m->avail) {
            m->avail = avail;
            if (DD_Availability_EventV2(m, avail) != 0)
                CDispatcher_SendError2Router(m->owner, msg_availFailed);
        }
    }
    return ret;
}
