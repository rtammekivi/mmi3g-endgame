/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCardDyn {
    void *owner;
    char pad04[0x18 - 0x04];
    void *oaCore;
    char pad1c[0x54 - 0x1c];
    int deviceId;
};

struct DevProp {
    int id;
    int deviceId;
    char name[64];
    char value[64];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int n) __asm__("FUN_08048c40");
int ObjectAccessCore_Device_AddV2(void *core, struct DevProp *p) __asm__("FUN_0807514c");

extern const char msg_invalid[] __asm__("s_082bfd28");
extern const char msg_add[] __asm__("s_082bfd6c");

int sVCardDyn_DevicePropertyAdd(struct VCardDyn *vc, const char *name, const char *value) __asm__("FUN_080a2360");

int sVCardDyn_DevicePropertyAdd(struct VCardDyn *vc, const char *name, const char *value)
{
    int ret = 1;
    struct DevProp p;

    if (vc == 0)
        ret = 5;
    else if (name == 0) {
        ret = 5;
        CDispatcher_SendError2Router(vc->owner, msg_invalid);
    } else if (value == 0) {
        ret = 5;
        CDispatcher_SendError2Router(vc->owner, msg_invalid);
    } else {
        StarRec_PAL_memset(&p, 0, sizeof(p));
        p.deviceId = vc->deviceId;
        StarRec_PAL_strncpy(p.name, name, 63);
        StarRec_PAL_strncpy(p.value, value, 63);
        if (ObjectAccessCore_Device_AddV2(vc->oaCore, &p) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(vc->owner, msg_add);
        }
    }
    return ret;
}
