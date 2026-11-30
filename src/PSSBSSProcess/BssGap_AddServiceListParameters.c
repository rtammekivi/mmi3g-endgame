/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGapProfile {
    unsigned short uuid;
    unsigned short version;
};

struct BssGap {
    void *owner;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_service_list[] __asm__("s_0835f7f0");
extern const char s_profile_list[] __asm__("s_0836519c");
extern const char s_version_list[] __asm__("s_08365204");
extern const char s_init_service[] __asm__("s_08365420");
extern const char s_init_profile[] __asm__("s_0836547c");
extern const char s_init_version[] __asm__("s_083654d8");
extern const char s_append_service[] __asm__("s_08365534");
extern const char s_append_profile[] __asm__("s_08365598");
extern const char s_append_version[] __asm__("s_083655fc");
extern const char s_add_service[] __asm__("s_08365660");
extern const char s_add_profile[] __asm__("s_083656bc");
extern const char s_add_version[] __asm__("s_08365718");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_AppendIntListFV(void *list, int value) __asm__("FUN_08048d58");
int StringList_Append(void *list, const char *s) __asm__("FUN_08046a3c");
void BssGap_CodNames(unsigned short major, char *major_name, char *minor_name) __asm__("FUN_081af1d0");

int BssGap_AddServiceListParameters(void *gcf, int nprofiles, struct BssGapProfile *profiles, int nservices,
                                    unsigned short *services) __asm__("FUN_081af60c");

int BssGap_AddServiceListParameters(void *gcf, int nprofiles, struct BssGapProfile *profiles, int nservices,
                                    unsigned short *services)
{
    char service[0x100];
    char profile[0x100];
    int ret = 0;
    void *svcList = 0;
    void *profList = 0;
    void *verList = 0;
    int i;
    int j;

    if (GCFStruct_InitListFV(&svcList, s_service_list) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_init_service);
    else if (GCFStruct_InitListFV(&profList, s_profile_list) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_init_profile);
    else if (GCFStruct_InitListFV(&verList, s_version_list) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_init_version);
    else {
        if (services != 0)
            for (i = 0; i < nservices; i++) {
                BssGap_CodNames(services[i], service, 0);
                if (StringList_Append(svcList, service) != 0)
                    CDispatcher_SendError2Router(bssgap.owner, s_append_service);
            }
        if (profiles != 0)
            for (j = 0; j < nprofiles; j++) {
                BssGap_CodNames(profiles[j].uuid, 0, profile);
                if (StringList_Append(profList, profile) != 0)
                    CDispatcher_SendError2Router(bssgap.owner, s_append_profile);
                else if (GCFStruct_AppendIntListFV(verList, profiles[j].version) != 0)
                    CDispatcher_SendError2Router(bssgap.owner, s_append_version);
            }
        if (GCFStruct_AppendFV(gcf, svcList) != 0)
            CDispatcher_SendError2Router(bssgap.owner, s_add_service);
        else if (GCFStruct_AppendFV(gcf, profList) != 0)
            CDispatcher_SendError2Router(bssgap.owner, s_add_profile);
        else if (GCFStruct_AppendFV(gcf, verList) != 0)
            CDispatcher_SendError2Router(bssgap.owner, s_add_version);
        else
            ret = 1;
    }
    return ret;
}
