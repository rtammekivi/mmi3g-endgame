/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMSDb {
    char pad[44];
    int handle;
    void *db;
};

struct SMS {
    void *owner;
    char pad04[0x64];
    char btaddr[0x5c];
    char name[0x78];
    struct SMSDb db;
    char imei[0x20];
    char simid[0x20];
    char imsi[0x20];
};

struct SMSDev {
    int id;
    int f04;
    char name[64];
    char pad[20];
};

extern const char d_082a6bbb[] __asm__("d_082a6bbb");
extern const char msg_storage[] __asm__("s_082a6b7c");
extern const char msg_add[] __asm__("s_082a6bc0");
extern const char key_simid[] __asm__("s_082a66fc");
extern const char msg_simid[] __asm__("s_082a6c0c");
extern const char key_imsi[] __asm__("s_082a6790");
extern const char msg_imsi[] __asm__("s_082a6c54");
extern const char key_btaddr[] __asm__("s_082a6820");
extern const char msg_btaddr[] __asm__("s_082a6c98");
extern const char key_imei[] __asm__("s_082a68b4");
extern const char msg_imei[] __asm__("s_082a6ce0");
extern const char msg_switchStr[] __asm__("s_082a6d24");
extern const char msg_switchInvalid[] __asm__("s_082a6d74");
extern const char key_switched[] __asm__("s_082a69d4");
extern const char msg_switched[] __asm__("s_082a6da0");
extern const char key_storage[] __asm__("s_082a6558");
extern const char msg_storageProp[] __asm__("s_082a6de8");
extern const char msg_unknown[] __asm__("s_082a6e30");

int SmsStorage_toStr(int v, const char **out) __asm__("FUN_08097a80");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
char *StarRec_PAL_strncat(char *d, const char *s, unsigned int n) __asm__("FUN_0804840c");
int ObjectAccessCore_Device_AddV2(void *db, int handle, struct SMSDev *dev) __asm__("FUN_08074674");
int sSMS_AddDeviceProperty(void *db, int id, const char *name, const char *value) __asm__("FUN_08091010");
int sSMS_GetSwitchStatePropertyString(unsigned int v, const char **out) __asm__("FUN_08090f94");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

int sSMS_CreateDevice(struct SMS *sms, unsigned int storage, unsigned int sw, int *id) __asm__("FUN_0809148c");

int sSMS_CreateDevice(struct SMS *sms, unsigned int storage, unsigned int sw, int *id)
{
    int ret = 1;
    const char *storageStr = 0;
    const char *swStr = 0;
    struct SMSDev dev;
    int e;

    e = SmsStorage_toStr(storage, &storageStr);
    if (e != 0) {
        ret = 5;
        CDispatcher_SendError2Router(sms->owner, msg_storage);
    } else {
        StarRec_PAL_memset(&dev, 0, sizeof(dev));
        StarRec_PAL_strncpy(dev.name, sms->name, 63);
        StarRec_PAL_strncat(dev.name, d_082a6bbb + 1, 63);
        StarRec_PAL_strncat(dev.name, storageStr, 63);
        dev.name[63] = 0;
        if (ObjectAccessCore_Device_AddV2(sms->db.db, sms->db.handle, &dev) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(sms->owner, msg_add);
        } else {
            *id = dev.id;
            if (storage <= 3) {
                if (storage != 1) {
                    if (sSMS_AddDeviceProperty(sms->db.db, dev.id, key_simid, sms->simid) != 1) {
                        ret = 5;
                        CDispatcher_SendError2Router(sms->owner, msg_simid);
                    } else if (sSMS_AddDeviceProperty(sms->db.db, dev.id, key_imsi, sms->imsi) != 1) {
                        ret = 5;
                        CDispatcher_SendError2Router(sms->owner, msg_imsi);
                    }
                }
                if (ret == 1 && (storage == 1 || storage == 2)) {
                    if (sSMS_AddDeviceProperty(sms->db.db, dev.id, key_btaddr, sms->btaddr) != 1) {
                        ret = 5;
                        CDispatcher_SendError2Router(sms->owner, msg_btaddr);
                    } else if (sSMS_AddDeviceProperty(sms->db.db, dev.id, key_imei, sms->imei) != 1) {
                        ret = 5;
                        CDispatcher_SendError2Router(sms->owner, msg_imei);
                    }
                }
                if (ret == 1) {
                __asm__ ("" : : "X" (storage == 1));
                    if (sSMS_GetSwitchStatePropertyString(sw, &swStr) != 1) {
                        ret = 5;
                        CDispatcher_SendError2Router(sms->owner, msg_switchStr);
                    } else if (swStr == 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(sms->owner, msg_switchInvalid);
                    } else if (sSMS_AddDeviceProperty(sms->db.db, dev.id, key_switched, swStr) != 1) {
                        ret = 5;
                        CDispatcher_SendError2Router(sms->owner, msg_switched);
                    } else if (sSMS_AddDeviceProperty(sms->db.db, dev.id, key_storage, storageStr) != 1) {
                        ret = 5;
                        CDispatcher_SendError2Router(sms->owner, msg_storageProp);
                    }
                }
            } else {
                ret = 5;
                CDispatcher_SendError2Router(sms->owner, msg_unknown);
            }
        }
    }
    return ret;
}
