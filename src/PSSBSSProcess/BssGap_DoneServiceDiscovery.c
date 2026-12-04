/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGapSvcConn {
    int used;
    char *device;
    char *instance;
    char *address;
    char *service;
};

struct BssGap {
    void *owner;
    char pad04[0x2c - 0x04];
    int maxConn;
    int connCount;
    struct BssGapSvcConn *conns;
};

struct BssUuid {
    int type;
    union {
        unsigned short u16;
        unsigned char u128[16];
    } v;
};

struct BssServiceList {
    unsigned short count;
    struct BssUuid *items[1];
};

struct BssProfile {
    struct BssUuid *uuid;
    unsigned short version;
};

struct BssProfileList {
    unsigned int count;
    struct BssProfile *items[1];
};

struct BssProfileEntry {
    unsigned short uuid;
    unsigned short version;
};

struct BtDev {
    char pad[0x130];
    unsigned int nprofiles;
    struct BssProfileEntry *profiles;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const unsigned char uuid_bths[16] __asm__("d_0836c020");
extern const unsigned char uuid_fbus_rfcomm[16] __asm__("d_0836c010");
extern const unsigned char uuid_fbus_l2cap[16] __asm__("d_0836c000");
extern const unsigned char uuid_syncml[16] __asm__("d_0836bff0");
extern const char s_sd_calloc_profile[] __asm__("s_08368bac");
extern const char s_sd_profile[] __asm__("s_08368c08");
extern const char s_sd_profile_uuid[] __asm__("s_08368c48");
extern const char s_sd_calloc_service[] __asm__("s_08368c80");
extern const char s_sd_service_uuid[] __asm__("s_08368cd0");
extern const char s_sd_evnt[] __asm__("s_08368d08");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int StarRec_PAL_memcmp(const void *a, const void *b, int n) __asm__("FUN_080492ec");
void *memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08047040");
unsigned bt_devIndex(const char *addr) __asm__("FUN_081e0994");
struct BtDev *bt_devGet(unsigned i) __asm__("FUN_081e08c8");
int bt_devSetList(const char *addr, unsigned n, const struct BssProfileEntry *data) __asm__("FUN_081e0c34");
int bt_devSetList2(const char *addr, unsigned n, const unsigned short *data) __asm__("FUN_081e0dac");
int BssGap_LookupCod(const char *name, unsigned short *major, unsigned short *minor) __asm__("FUN_081a998c");
int BssGap_EvntServiceListChanged(const char *address, unsigned int nprofiles, struct BssProfileEntry *profiles,
                                  unsigned int nservices, unsigned short *services) __asm__("FUN_081b2354");

void BssGap_DoneServiceDiscovery(const char *address, struct BssServiceList *services, struct BssProfileList *profiles)
    __asm__("FUN_081b2474");

static void AddConnProfiles(const char *address, struct BssProfileEntry *list, unsigned int *n)
{
    struct BssProfileEntry e;
    struct BtDev *dev;
    int i = 0;
    unsigned int k;

    dev = bt_devGet(bt_devIndex(address));
    if (dev == 0)
        return;
    for (; i < bssgap.maxConn; i++) {
        if (bssgap.conns[i].used != 0 && StarRec_PAL_strcmp(address, bssgap.conns[i].address) == 0
            && BssGap_LookupCod(bssgap.conns[i].service, 0, &e.uuid) != 0) {
            for (k = 0; k < *n; k++)
                if (list[k].uuid == e.uuid)
                    break;
            if (k == *n) {
                for (k = 0; k < dev->nprofiles; k++) {
                    if (dev->profiles[k].uuid == e.uuid) {
                        e.version = dev->profiles[k].version;
                        break;
                    }
                }
                if (k >= dev->nprofiles)
                    e.version = 0;
                memcpy(&list[*n], &e, 4);
                (*n)++;
            }
        }
    }
}

static void AddConnServices(const char *address, unsigned short *list, unsigned int *n)
{
    unsigned short uuid;
    int i;
    unsigned int k;

    for (i = 0; i < bssgap.maxConn; i++) {
        if (bssgap.conns[i].used != 0 && StarRec_PAL_strcmp(address, bssgap.conns[i].address) == 0
            && BssGap_LookupCod(bssgap.conns[i].service, &uuid, 0) != 0) {
            for (k = 0; k < *n; k++)
                if (list[k] == uuid)
                    break;
            if (k == *n) {
                list[*n] = uuid;
                (*n)++;
            }
        }
    }
}

void BssGap_DoneServiceDiscovery(const char *address, struct BssServiceList *services, struct BssProfileList *profiles)
{
    if (address != 0 && services != 0 && profiles != 0) {
        struct BssProfileEntry *profileList = 0;
        unsigned int nprofiles = 0;
        unsigned short *serviceList = 0;
        unsigned int nservices = 0;
        unsigned int i;
        unsigned int s;
        struct BssProfile *p;
        struct BssUuid *u;

        profileList = internStarRec_PAL_calloc(profiles->count + bssgap.maxConn, 4);
        if (profileList == 0)
            CDispatcher_SendError2Router(bssgap.owner, s_sd_calloc_profile);
        else {
            for (i = 0; i < profiles->count; i++) {
                p = profiles->items[i];
                if (p == 0)
                    CDispatcher_SendError2Router(bssgap.owner, s_sd_profile);
                else if ((u = p->uuid) == 0)
                    CDispatcher_SendError2Router(bssgap.owner, s_sd_profile_uuid);
                else if (u->type == 0) {
                    profileList[nprofiles].uuid = u->v.u16;
                    profileList[nprofiles].version = p->version;
                    nprofiles++;
                } else if (u->type == 2) {
                    if (StarRec_PAL_memcmp(u->v.u128, uuid_bths, 16) == 0) {
                        profileList[nprofiles].uuid = 0xbe55;
                        profileList[nprofiles].version = p->version;
                        nprofiles++;
                    } else if (StarRec_PAL_memcmp(u->v.u128, uuid_fbus_rfcomm, 16) == 0) {
                        profileList[nprofiles].uuid = 0xbe56;
                        profileList[nprofiles].version = p->version;
                        nprofiles++;
                    } else if (StarRec_PAL_memcmp(u->v.u128, uuid_fbus_l2cap, 16) == 0) {
                        profileList[nprofiles].uuid = 0xbe57;
                        profileList[nprofiles].version = p->version;
                        nprofiles++;
                    } else if (StarRec_PAL_memcmp(u->v.u128, uuid_syncml, 16) == 0) {
                        profileList[nprofiles].uuid = 0xbe58;
                        profileList[nprofiles].version = p->version;
                        nprofiles++;
                    }
                }
            }
            AddConnProfiles(address, profileList, &nprofiles);
        }
        bt_devSetList(address, nprofiles, profileList);
        serviceList = internStarRec_PAL_calloc(services->count + bssgap.maxConn, 2);
        if (serviceList == 0)
            CDispatcher_SendError2Router(bssgap.owner, s_sd_calloc_service);
        else {
            for (s = 0; s < services->count; s++) {
                if (services->items[s] == 0)
                    CDispatcher_SendError2Router(bssgap.owner, s_sd_service_uuid);
                else if (services->items[s]->type == 0)
                    serviceList[nservices++] = services->items[s]->v.u16;
                else if (services->items[s]->type == 2) {
                    if (StarRec_PAL_memcmp(services->items[s]->v.u128, uuid_bths, 16) == 0)
                        serviceList[nservices++] = 0xbe55;
                    else if (StarRec_PAL_memcmp(services->items[s]->v.u128, uuid_fbus_rfcomm, 16) == 0)
                        serviceList[nservices++] = 0xbe56;
                    else if (StarRec_PAL_memcmp(services->items[s]->v.u128, uuid_fbus_l2cap, 16) == 0)
                        serviceList[nservices++] = 0xbe57;
                    else if (StarRec_PAL_memcmp(services->items[s]->v.u128, uuid_syncml, 16) == 0)
                        serviceList[nservices++] = 0xbe58;
                }
            }
            AddConnServices(address, serviceList, &nservices);
        }
        bt_devSetList2(address, nservices, serviceList);
        if (BssGap_EvntServiceListChanged(address, nprofiles, profileList, nservices, serviceList) != 1)
            CDispatcher_SendError2Router(bssgap.owner, s_sd_evnt);
        internStarRec_PAL_free(profileList);
        internStarRec_PAL_free(serviceList);
    }
}
