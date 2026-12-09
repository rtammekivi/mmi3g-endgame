/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-if-conversion */
#include "rcssmsg.h"

struct RcssEnum;

struct RcssNode {
    struct RcssNode *next;
    int pad[4];
    int value;
};

struct RcssMsgIn {
    int type;
    char pad[0x14];
    struct RcssNode *root;
};

struct AbProfileEntry {
    unsigned char profile;
    char imei[50];
    char imsi[40];
    char name[41];
    unsigned char home;
    unsigned char mem;
    int access;
};

struct AbProfileInfo {
    int used;
    int count;
    int total;
    struct AbProfileEntry entry[6];
};

int RcssMsg_GetInt(struct RcssMsgIn *msg, const char *id, int *out) __asm__("FUN_08107bd8");
int RcssEnum_ToValue(const struct RcssEnum *t, const char *name) __asm__("FUN_08107b68");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int GCFStruct_GetNextFV4Name(struct RcssNode *root, const char *name, struct RcssNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct RcssNode *node, int *count) __asm__("FUN_080492d0");
int RcssMsgReceive_AbProfileGetInfo(struct RcssSrv *s, struct RcssMsgIn *msg) __asm__("FUN_0810cff8");

extern const struct RcssEnum Rcss_abAccessEnum[] __asm__("d_08303d78");
extern const char msg_agInvalid[] __asm__("s_082fc7ac");
extern const char id_used[] __asm__("s_082f7be0");
extern const char msg_agUsedError[] __asm__("s_082fc7e0");
extern const char msg_agUsedInfo[] __asm__("s_082fc824");
extern const char id_agCount[] __asm__("d_082fc87c");
extern const char msg_agCount[] __asm__("s_082fc880");
extern const char id_total[] __asm__("s_082f7c34");
extern const char msg_agTotal[] __asm__("s_082fc8c4");
extern const char msg_agResp[] __asm__("s_082fd02c");

extern const char id_profileL[] __asm__("s_082fc908");
extern const char msg_profileLGet[] __asm__("s_082fc918");
extern const char msg_profileLCount[] __asm__("s_082fcbc0");
extern const char msg_profileLDiffer[] __asm__("s_082fcc10");
extern const char id_imeiL[] __asm__("s_082fc96c");
extern const char msg_imeiLGet[] __asm__("s_082fc978");
extern const char msg_imeiLCount[] __asm__("s_082fcc5c");
extern const char msg_imeiLDiffer[] __asm__("s_082fccb0");
extern const char id_imsiL[] __asm__("s_082fc9d0");
extern const char msg_imsiLGet[] __asm__("s_082fc9dc");
extern const char msg_imsiLCount[] __asm__("s_082fccfc");
extern const char msg_imsiLDiffer[] __asm__("s_082fcd50");
extern const char id_nameL[] __asm__("s_082f6c4c");
extern const char msg_nameLGet[] __asm__("s_082fca34");
extern const char msg_nameLCount[] __asm__("s_082fcd9c");
extern const char msg_nameLDiffer[] __asm__("s_082fcdf0");
extern const char id_homeL[] __asm__("s_082fca8c");
extern const char msg_homeLGet[] __asm__("s_082fca98");
extern const char msg_homeLCount[] __asm__("s_082fce3c");
extern const char msg_homeLDiffer[] __asm__("s_082fce90");
extern const char id_memL[] __asm__("s_082fcaf0");
extern const char msg_memLGet[] __asm__("s_082fcafc");
extern const char msg_memLCount[] __asm__("s_082fcedc");
extern const char msg_memLDiffer[] __asm__("s_082fcf30");
extern const char id_accessL[] __asm__("s_082fcb54");
extern const char msg_accessLGet[] __asm__("s_082fcb60");
extern const char msg_accessLCount[] __asm__("s_082fcf7c");
extern const char msg_accessLDiffer[] __asm__("s_082fcfd8");

int RcssMsgReceive_AbProfileGetInfo(struct RcssSrv *s, struct RcssMsgIn *msg)
{
    struct AbProfileInfo info;
    struct RcssNode *profileL = 0;
    struct RcssNode *imeiL = 0;
    struct RcssNode *imsiL = 0;
    struct RcssNode *nameL = 0;
    struct RcssNode *homeL = 0;
    struct RcssNode *memL = 0;
    struct RcssNode *accessL = 0;
    int cnt = 0;
    int ok = 1;
    struct AbProfileEntry *e;
    int i;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_agInvalid);
        ok = 0;
    } else {
        if (RcssMsg_GetInt(msg, id_used, &info.used) != 0) {
            if (msg->type == 4) {
                ok = 0;
                CDispatcher_SendError2Router(s->owner, msg_agUsedError);
            } else {
                CDispatcher_SendInfo2Router(s->owner, msg_agUsedInfo);
                return 3;
            }
        }
        if (ok == 0)
            return 0;
        if (RcssMsg_GetInt(msg, id_agCount, &info.count) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_agCount);
            ok = 0;
        } else if (RcssMsg_GetInt(msg, id_total, &info.total) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_agTotal);
            ok = 0;
        }
        if (ok == 0)
            return 0;

        if (GCFStruct_GetNextFV4Name(msg->root, id_profileL, &profileL) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_profileLGet);
            ok = 0;
            goto done;
        }
        if (GCFStruct_GetNextFV4Name(msg->root, id_imeiL, &imeiL) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_imeiLGet);
            ok = 0;
            goto done;
        }
        if (__builtin_expect(GCFStruct_GetNextFV4Name(msg->root, id_imsiL, &imsiL) != 0, 1)) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_imsiLGet);
            ok = 0;
            goto done;
        }
        if (GCFStruct_GetNextFV4Name(msg->root, id_nameL, &nameL) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_nameLGet);
            ok = 0;
            goto done;
        }
        if (GCFStruct_GetNextFV4Name(msg->root, id_homeL, &homeL) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_homeLGet);
            ok = 0;
            goto done;
        }
        if (GCFStruct_GetNextFV4Name(msg->root, id_memL, &memL) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_memLGet);
            ok = 0;
            goto done;
        }
        if (GCFStruct_GetNextFV4Name(msg->root, id_accessL, &accessL) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_accessLGet);
            ok = 0;
            goto done;
        }
        if (GCFStruct_CountListElements(profileL, &cnt) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_profileLCount);
            ok = 0;
            goto done;
        }
        if (cnt != info.used) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_profileLDiffer);
            ok = 0;
            goto done;
        }
        if (GCFStruct_CountListElements(imeiL, &cnt) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_imeiLCount);
            ok = 0;
            goto done;
        }
        if (cnt != info.used) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_imeiLDiffer);
            ok = 0;
            goto done;
        }
        if (GCFStruct_CountListElements(imsiL, &cnt) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_imsiLCount);
            ok = 0;
            goto done;
        }
        if (cnt != info.used) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_imsiLDiffer);
            ok = 0;
            goto done;
        }
        if (GCFStruct_CountListElements(nameL, &cnt) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_nameLCount);
            ok = 0;
            goto done;
        }
        if (cnt != info.used) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_nameLDiffer);
            ok = 0;
            goto done;
        }
        if (GCFStruct_CountListElements(homeL, &cnt) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_homeLCount);
            ok = 0;
            goto done;
        }
        if (cnt != info.used) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_homeLDiffer);
            ok = 0;
            goto done;
        }
        if (GCFStruct_CountListElements(memL, &cnt) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_memLCount);
            ok = 0;
            goto done;
        }
        if (cnt != info.used) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_memLDiffer);
            ok = 0;
            goto done;
        }
        if (GCFStruct_CountListElements(accessL, &cnt) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_accessLCount);
            ok = 0;
            goto done;
        }
        if (cnt != info.used) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_accessLDiffer);
            ok = 0;
            goto done;
        }
        if (cnt != 0) {
            profileL = (struct RcssNode *)profileL->value;
            imeiL = (struct RcssNode *)imeiL->value;
            imsiL = (struct RcssNode *)imsiL->value;
            nameL = (struct RcssNode *)nameL->value;
            homeL = (struct RcssNode *)homeL->value;
            memL = (struct RcssNode *)memL->value;
            accessL = (struct RcssNode *)accessL->value;
            i = 0;
            while (profileL != 0) {
                info.entry[i].profile = profileL->value;
                profileL = profileL->next;
                StarRec_PAL_strncpy(info.entry[i].imei, (const char *)imeiL->value, 49);
                imeiL = imeiL->next;
                StarRec_PAL_strncpy(info.entry[i].imsi, (const char *)imsiL->value, 39);
                imeiL = imsiL->next;
                StarRec_PAL_strncpy(info.entry[i].name, (const char *)nameL->value, 40);
                nameL = nameL->next;
                info.entry[i].home = homeL->value;
                homeL = homeL->next;
                info.entry[i].mem = memL->value;
                memL = memL->next;
                info.entry[i].access = RcssEnum_ToValue(Rcss_abAccessEnum, (const char *)accessL->value);
                accessL = accessL->next;
                i++;
            }
        }
done:
        if (ok == 0)
            return 0;
        if (GRemote_onSendResp(s->grc, 0xb6, &info, 0) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_agResp);
            ok = 0;
        }
    }
    { int r = 3; if (ok == 0) r = 0; return r; }
}
