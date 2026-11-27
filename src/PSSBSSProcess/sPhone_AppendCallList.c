/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhoneCall {
    int state;
    int rhState;
    char number[0xa4];
    int numberType;
    char name[0xa8];
    int mode;
    int conference;
    int type;
    int releaseCause;
    int pad168;
};

struct sPhone {
    void *owner;
    char pad04[0xec - 0x04];
    struct sPhoneCall call[8];
    char pad[0xf3c - 0xec - 8 * 0x16c];
    void *emergencyNumbers;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_AppendIntListFV(void *list, int value) __asm__("FUN_08048d58");
int GCFStruct_AppendStringListFV(void *list, const char *s) __asm__("FUN_08046a3c");
int GCFStruct_AppendIdentListFV(void *list, const char *ident) __asm__("FUN_08047388");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int GCFStrArray_GetNumOfItems(void *a, int *n) __asm__("FUN_08047580");
int GCFStrArray_Get(void *a, int i, char **s) __asm__("FUN_08047334");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_FreeFV(void *list) __asm__("FUN_080484b4");
int sPhone_AppendCallList(void *handle, void *gcf) __asm__("FUN_08121584");

extern const char msg_aclInvalid[] __asm__("s_0831870c");
extern const char id_callIdList[] __asm__("s_08318738");
extern const char id_callStateList[] __asm__("s_08318748");
extern const char id_callTypeList[] __asm__("s_08318758");
extern const char id_numberList[] __asm__("s_08318768");
extern const char id_numberTypeList[] __asm__("s_08318774");
extern const char id_callNameList[] __asm__("s_08318788");
extern const char id_conferenceList[] __asm__("s_08318798");
extern const char id_rhStateList[] __asm__("s_083187a8");
extern const char id_releaseCauseList[] __asm__("s_083187b8");
extern const char id_modeList[] __asm__("s_083187cc");
extern const char msg_aclInitList[] __asm__("s_083187d8");
extern const char msg_aclAppend[] __asm__("s_08318810");
extern const char msg_aclStringList[] __asm__("s_08318848");
extern const char msg_aclIntList[] __asm__("s_08318888");
extern const char st_idle[] __asm__("s_083188c8");
extern const char st_dialling[] __asm__("s_083188e0");
extern const char st_alerting[] __asm__("s_083188fc");
extern const char st_ringing[] __asm__("s_08318918");
extern const char st_active[] __asm__("s_08318930");
extern const char st_onHold[] __asm__("s_08318948");
extern const char st_waiting[] __asm__("s_08318960");
extern const char msg_aclIdentList[] __asm__("s_08318978");
extern const char ty_normal[] __asm__("s_083189b8");
extern const char ty_emergency[] __asm__("s_083189d0");
extern const char ty_undefined[] __asm__("s_083189ec");
extern const char msg_aclNumItems[] __asm__("s_08318a08");
extern const char msg_aclGet[] __asm__("s_08318a48");
extern const char rh_off[] __asm__("s_08318a7c");
extern const char rh_on[] __asm__("s_08318a9c");
extern const char rc_unknown[] __asm__("s_08318ab8");
extern const char rc_busy[] __asm__("s_08318ad4");
extern const char rc_noCarrier[] __asm__("s_08318aec");
extern const char rc_noDialtone[] __asm__("s_08318b0c");
extern const char rc_noAnswer[] __asm__("s_08318b2c");
extern const char rc_delayed[] __asm__("s_08318b4c");
extern const char rc_blacklisted[] __asm__("s_08318b68");
extern const char rc_rejected[] __asm__("s_08318b88");
extern const char md_unknown[] __asm__("s_08318ba4");
extern const char md_voice[] __asm__("s_08318bbc");
extern const char md_data[] __asm__("s_08318bd4");
extern const char md_fax[] __asm__("s_08318be8");
extern const char md_voiceFfDataVoice[] __asm__("s_08318bfc");
extern const char md_altVoiceDataVoice[] __asm__("s_08318c20");
extern const char md_altVoiceFaxVoice[] __asm__("s_08318c44");
extern const char md_voiceFfDataData[] __asm__("s_08318c68");
extern const char md_altVoiceDataData[] __asm__("s_08318c8c");
extern const char md_altVoiceFaxFax[] __asm__("s_08318cb0");

int sPhone_AppendCallList(void *handle, void *gcf)
{
    int err = 0;
    struct sPhone *p;
    void *idList = 0;
    void *stateList = 0;
    void *typeList = 0;
    void *numberList = 0;
    void *numberTypeList = 0;
    void *nameList = 0;
    void *conferenceList = 0;
    void *releaseCauseList = 0;
    void *rhStateList = 0;
    void *modeList = 0;
    char *str = 0;
    int n = 0;
    const char *s;
    int i;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (gcf == 0) {
            CDispatcher_SendError2Router(p->owner, msg_aclInvalid);
            err = 1;
        } else if (GCFStruct_InitListFV(&idList, id_callIdList) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_aclInitList);
            err = 1;
        } else if (GCFStruct_InitListFV(&stateList, id_callStateList) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_aclInitList);
            err = 1;
        } else if (GCFStruct_InitListFV(&typeList, id_callTypeList) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_aclInitList);
            err = 1;
        } else if (GCFStruct_InitListFV(&numberList, id_numberList) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_aclInitList);
            err = 1;
        } else if (GCFStruct_InitListFV(&numberTypeList, id_numberTypeList) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_aclInitList);
            err = 1;
        } else if (GCFStruct_InitListFV(&nameList, id_callNameList) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_aclInitList);
            err = 1;
        } else if (GCFStruct_InitListFV(&conferenceList, id_conferenceList) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_aclInitList);
            err = 1;
        } else if (GCFStruct_InitListFV(&rhStateList, id_rhStateList) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_aclInitList);
            err = 1;
        } else if (GCFStruct_InitListFV(&releaseCauseList, id_releaseCauseList) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_aclInitList);
            err = 1;
        } else if (GCFStruct_InitListFV(&modeList, id_modeList) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_aclInitList);
            err = 1;
        } else if (GCFStruct_AppendFV(gcf, idList) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_aclAppend);
            err = 1;
        } else if (GCFStruct_AppendFV(gcf, stateList) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_aclAppend);
            err = 1;
        } else if (GCFStruct_AppendFV(gcf, typeList) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_aclAppend);
            err = 1;
        } else if (GCFStruct_AppendFV(gcf, numberList) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_aclAppend);
            err = 1;
        } else if (GCFStruct_AppendFV(gcf, numberTypeList) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_aclAppend);
            err = 1;
        } else if (GCFStruct_AppendFV(gcf, nameList) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_aclAppend);
            err = 1;
        } else if (GCFStruct_AppendFV(gcf, conferenceList) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_aclAppend);
            err = 1;
        } else if (GCFStruct_AppendFV(gcf, rhStateList) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_aclAppend);
            err = 1;
        } else if (GCFStruct_AppendFV(gcf, releaseCauseList) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_aclAppend);
            err = 1;
        } else if (GCFStruct_AppendFV(gcf, modeList) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_aclAppend);
            err = 1;
        } else {
            for (i = 0; i < 8; i++) {
                if (GCFStruct_AppendIntListFV(idList, i + 1) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_aclIntList);
                    err = 1;
                } else if (GCFStruct_AppendStringListFV(numberList, p->call[i].number) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_aclStringList);
                    err = 1;
                } else if (GCFStruct_AppendIntListFV(numberTypeList, p->call[i].numberType) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_aclIntList);
                    err = 1;
                } else if (GCFStruct_AppendStringListFV(nameList, p->call[i].name) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_aclStringList);
                    err = 1;
                } else if (GCFStruct_AppendIntListFV(conferenceList, p->call[i].conference) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_aclIntList);
                    err = 1;
                } else {
                    switch (p->call[i].state) {
                    case 0: s = st_idle; break;
                    case 1: s = st_dialling; break;
                    case 2: s = st_dialling; break;
                    case 3: s = st_alerting; break;
                    case 4: s = st_ringing; break;
                    case 5: s = st_active; break;
                    case 6: s = st_onHold; break;
                    case 7: s = st_waiting; break;
                    default: s = st_idle; break;
                    }
                    if (GCFStruct_AppendIdentListFV(stateList, s) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_aclIdentList);
                        err = 1;
                    }
                }
                if (err == 0) {
                    switch (p->call[i].type) {
                    case 0: s = ty_normal; break;
                    case 1: s = ty_emergency; break;
                    default: s = ty_undefined; break;
                    }
                    if (p->call[i].state != 0 && StarRec_PAL_strlen(p->call[i].number) != 0 && s == ty_normal) {
                        if (GCFStrArray_GetNumOfItems(p->emergencyNumbers, &n) != 0) {
                            err = 1;
                            CDispatcher_SendError2Router(p->owner, msg_aclNumItems);
                        } else
                            while (n != 0) {
                                n--;
                                if (GCFStrArray_Get(p->emergencyNumbers, n, &str) != 0) {
                                    err = 1;
                                    CDispatcher_SendError2Router(p->owner, msg_aclGet);
                                    n = 0;
                                } else if (StarRec_PAL_strcmp(p->call[i].number, str) == 0) {
                                    s = ty_emergency;
                                    n = 0;
                                }
                            }
                    }
                    if (GCFStruct_AppendIdentListFV(typeList, s) != 0) {
                        err = 1;
                        CDispatcher_SendError2Router(p->owner, msg_aclIdentList);
                    }
                }
                if (err == 0) {
                    switch (p->call[i].rhState) {
                    case 0: s = rh_off; break;
                    case 1: s = rh_on; break;
                    default: s = rh_off; break;
                    }
                    if (GCFStruct_AppendIdentListFV(rhStateList, s) != 0) {
                        err = 1;
                        CDispatcher_SendError2Router(p->owner, msg_aclIdentList);
                    }
                }
                if (err == 0) {
                    switch (p->call[i].releaseCause) {
                    case 1: s = rc_busy; break;
                    case 2: s = rc_noCarrier; break;
                    case 3: s = rc_noDialtone; break;
                    case 4: s = rc_noAnswer; break;
                    case 5: s = rc_delayed; break;
                    case 6: s = rc_blacklisted; break;
                    case 7: s = rc_rejected; break;
                    default: s = rc_unknown; break;
                    }
                    if (GCFStruct_AppendIdentListFV(releaseCauseList, s) != 0) {
                        err = 1;
                        CDispatcher_SendError2Router(p->owner, msg_aclIdentList);
                    }
                }
                if (err == 0) {
                    switch (p->call[i].mode) {
                    case 0: s = md_voice; break;
                    case 1: s = md_data; break;
                    case 2: s = md_fax; break;
                    case 3: s = md_voiceFfDataVoice; break;
                    case 4: s = md_altVoiceDataVoice; break;
                    case 5: s = md_altVoiceFaxVoice; break;
                    case 6: s = md_voiceFfDataData; break;
                    case 7: s = md_altVoiceDataData; break;
                    case 8: s = md_altVoiceFaxFax; break;
                    default: s = md_unknown; break;
                    }
                    if (GCFStruct_AppendIdentListFV(modeList, s) != 0) {
                        err = 1;
                        CDispatcher_SendError2Router(p->owner, msg_aclIdentList);
                    }
                }
            }
        }
        if (err != 0) {
            if (idList != 0)
                GCFStruct_FreeFV(idList);
            if (stateList != 0)
                GCFStruct_FreeFV(stateList);
            if (typeList != 0)
                GCFStruct_FreeFV(typeList);
            if (numberList != 0)
                GCFStruct_FreeFV(numberList);
            if (numberTypeList != 0)
                GCFStruct_FreeFV(numberTypeList);
            if (nameList != 0)
                GCFStruct_FreeFV(nameList);
            if (conferenceList != 0)
                GCFStruct_FreeFV(conferenceList);
            if (rhStateList != 0)
                GCFStruct_FreeFV(rhStateList);
        }
    }
    return err;
}
