/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfList;

struct BssGapCall {
    void *call;
    void *timer;
};

struct BssGap {
    void *owner;
    char pad04[0x530 - 0x04];
    struct BssGapCall serviceQuery;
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

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const unsigned char uuid_bths[16] __asm__("d_0836c020");
extern const unsigned char uuid_fbus_rfcomm[16] __asm__("d_0836c010");
extern const unsigned char uuid_fbus_l2cap[16] __asm__("d_0836c000");
extern const unsigned char uuid_syncml[16] __asm__("d_0836bff0");
extern const char s_timeout[] __asm__("s_0835d98c");
extern const char s_service_list[] __asm__("s_0835f7f0");
extern const char s_profile_list[] __asm__("s_0836519c");
extern const char s_version_list[] __asm__("s_08365204");
extern const char s_BTHS[] __asm__("s_0835cc60");
extern const char s_FBUS_RFCOMM[] __asm__("s_0835cc68");
extern const char s_FBUS_L2CAP[] __asm__("s_0835cc74");
extern const char s_SyncMLClient[] __asm__("s_0835cc80");
extern const char s_SyncML[] __asm__("s_0835cc90");
extern const char s_rq_invalid[] __asm__("s_083650e8");
extern const char s_rq_stop[] __asm__("s_08365114");
extern const char s_rq_init_service[] __asm__("s_08365144");
extern const char s_rq_init_profile[] __asm__("s_083651ac");
extern const char s_rq_init_version[] __asm__("s_08365214");
extern const char s_rq_append_string[] __asm__("s_0836526c");
extern const char s_rq_append_int[] __asm__("s_083652ac");
extern const char s_rq_append_service[] __asm__("s_083652e8");
extern const char s_rq_append_profile[] __asm__("s_08365340");
extern const char s_rq_append_version[] __asm__("s_08365398");
extern const char s_rq_common[] __asm__("s_083653f0");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int StarRec_PAL_memcmp(const void *a, const void *b, int n) __asm__("FUN_080492ec");
int GCFStruct_InitListFV(struct GcfList **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendStringListFV(struct GcfList *list, const char *s) __asm__("FUN_08046a3c");
int GCFStruct_AppendIntListFV(struct GcfList *list, int value) __asm__("FUN_08048d58");
int GCFStruct_AppendFV(void *gcf, struct GcfList *list) __asm__("FUN_080471ac");
int BSS_StopTimer(void *timer) __asm__("FUN_081a8f78");
void BssGap_UuidNames(unsigned short uuid, char *service, char *profile) __asm__("FUN_081af1d0");
int BssGap_RespCommon(void *x, const char *error) __asm__("FUN_081aa30c");

int BssGap_RespServiceListQuery(const char *error, struct BssServiceList *services, struct BssProfileList *profiles) __asm__("FUN_081af288");

int BssGap_RespServiceListQuery(const char *error, struct BssServiceList *services, struct BssProfileList *profiles)
{
    char service[256];
    char profile[256];
    struct GcfList *serviceList;
    struct GcfList *profileList;
    struct GcfList *versionList;
    struct BssGap *g = &bssgap;
    int ok = 0;
    unsigned short i;
    unsigned int k;

    serviceList = 0;
    profileList = 0;
    versionList = 0;
    if (bssgap.serviceQuery.call == 0)
        CDispatcher_SendError2Router(g->owner, s_rq_invalid);
    else if (StarRec_PAL_strcmp(error, s_timeout) != 0 && BSS_StopTimer(g->serviceQuery.timer) == 0)
        CDispatcher_SendError2Router(g->owner, s_rq_stop);
    else if (GCFStruct_InitListFV(&serviceList, s_service_list) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_rq_init_service);
    else if (GCFStruct_InitListFV(&profileList, s_profile_list) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_rq_init_profile);
    else if (GCFStruct_InitListFV(&versionList, s_version_list) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_rq_init_version);
    else {
        if (services != 0) {
            for (i = 0; i < services->count; i++) {
                if (services->items[i]->type == 0) {
                    BssGap_UuidNames(services->items[i]->v.u16, service, 0);
                    if (GCFStruct_AppendStringListFV(serviceList, service) != 0)
                        CDispatcher_SendError2Router(bssgap.owner, s_rq_append_string);
                } else if (services->items[i]->type == 2) {
                    if (StarRec_PAL_memcmp(services->items[i]->v.u128, uuid_bths, 16) == 0) {
                        if (GCFStruct_AppendStringListFV(serviceList, s_BTHS) != 0)
                            CDispatcher_SendError2Router(bssgap.owner, s_rq_append_string);
                    } else if (StarRec_PAL_memcmp(services->items[i]->v.u128, uuid_fbus_rfcomm, 16) == 0) {
                        if (GCFStruct_AppendStringListFV(serviceList, s_FBUS_RFCOMM) != 0)
                            CDispatcher_SendError2Router(bssgap.owner, s_rq_append_string);
                    } else if (StarRec_PAL_memcmp(services->items[i]->v.u128, uuid_fbus_l2cap, 16) == 0) {
                        if (GCFStruct_AppendStringListFV(serviceList, s_FBUS_L2CAP) != 0)
                            CDispatcher_SendError2Router(bssgap.owner, s_rq_append_string);
                    } else if (StarRec_PAL_memcmp(services->items[i]->v.u128, uuid_syncml, 16) == 0) {
                        if (GCFStruct_AppendStringListFV(serviceList, s_SyncMLClient) != 0)
                            CDispatcher_SendError2Router(bssgap.owner, s_rq_append_string);
                    }
                }
            }
        }
        if (profiles != 0) {
            for (k = 0; k < profiles->count; k++) {
                if (profiles->items[k]->uuid->type == 0) {
                    BssGap_UuidNames(profiles->items[k]->uuid->v.u16, 0, profile);
                    if (GCFStruct_AppendStringListFV(profileList, profile) != 0)
                        CDispatcher_SendError2Router(bssgap.owner, s_rq_append_string);
                    else if (GCFStruct_AppendIntListFV(versionList, profiles->items[k]->version) != 0)
                        CDispatcher_SendError2Router(bssgap.owner, s_rq_append_int);
                } else if (profiles->items[k]->uuid->type == 2) {
                    if (StarRec_PAL_memcmp(profiles->items[k]->uuid->v.u128, uuid_bths, 16) == 0) {
                        if (GCFStruct_AppendStringListFV(profileList, s_BTHS) != 0)
                            CDispatcher_SendError2Router(bssgap.owner, s_rq_append_string);
                        else if (GCFStruct_AppendIntListFV(versionList, profiles->items[k]->version) != 0)
                            CDispatcher_SendError2Router(bssgap.owner, s_rq_append_int);
                    } else if (StarRec_PAL_memcmp(profiles->items[k]->uuid->v.u128, uuid_fbus_rfcomm, 16) == 0) {
                        if (GCFStruct_AppendStringListFV(profileList, s_FBUS_RFCOMM) != 0)
                            CDispatcher_SendError2Router(bssgap.owner, s_rq_append_string);
                        else if (GCFStruct_AppendIntListFV(versionList, profiles->items[k]->version) != 0)
                            CDispatcher_SendError2Router(bssgap.owner, s_rq_append_int);
                    } else if (StarRec_PAL_memcmp(profiles->items[k]->uuid->v.u128, uuid_fbus_l2cap, 16) == 0) {
                        if (GCFStruct_AppendStringListFV(profileList, s_FBUS_L2CAP) != 0)
                            CDispatcher_SendError2Router(bssgap.owner, s_rq_append_string);
                        else if (GCFStruct_AppendIntListFV(versionList, profiles->items[k]->version) != 0)
                            CDispatcher_SendError2Router(bssgap.owner, s_rq_append_int);
                    } else if (StarRec_PAL_memcmp(profiles->items[k]->uuid->v.u128, uuid_syncml, 16) == 0) {
                        if (GCFStruct_AppendStringListFV(profileList, s_SyncML) != 0)
                            CDispatcher_SendError2Router(bssgap.owner, s_rq_append_string);
                        else if (GCFStruct_AppendIntListFV(versionList, profiles->items[k]->version) != 0)
                            CDispatcher_SendError2Router(bssgap.owner, s_rq_append_int);
                    }
                }
            }
        }
        if (GCFStruct_AppendFV(bssgap.serviceQuery.call, serviceList) != 0)
            CDispatcher_SendError2Router(bssgap.owner, s_rq_append_service);
        else if (GCFStruct_AppendFV(bssgap.serviceQuery.call, profileList) != 0)
            CDispatcher_SendError2Router(bssgap.owner, s_rq_append_profile);
        else if (GCFStruct_AppendFV(bssgap.serviceQuery.call, versionList) != 0)
            CDispatcher_SendError2Router(bssgap.owner, s_rq_append_version);
        else if (BssGap_RespCommon(&bssgap.serviceQuery, error) == 0)
            CDispatcher_SendError2Router(bssgap.owner, s_rq_common);
        else
            ok = 1;
    }
    return ok;
}
