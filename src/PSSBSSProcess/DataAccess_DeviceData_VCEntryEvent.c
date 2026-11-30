/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
    char pad04[56 - 4];
    void *eventDest;
};

struct VCParseResult {
    char pad0[0x438 - 0x0];
    char tel[0x539 - 0x438];
    char name0[0x63a - 0x539];
    char name1[0x6bb - 0x63a];
    char name2[0x6fc - 0x6bb];
    char name3[0x73d - 0x6fc];
    char name4[0xc59 - 0x73d];
    char fn0[0xd5a - 0xc59];
    char fn1[0xddb - 0xd5a];
    char fn2[0xe1c - 0xddb];
    char fn3[0xe5d - 0xe1c];
    char fn4[0xea0 - 0xe5d];
    int cls;
    char note[0xeec - 0xea4];
    unsigned char enc0;
    unsigned char enc2;
    unsigned char enc1;
    char padeef[0xf2c - 0xeef];
    char bday[0xf32 - 0xf2c];
    char postOffice[0xf73 - 0xf32];
    char extendAdr[0xfb4 - 0xf73];
    char street[0x10b5 - 0xfb4];
    char locality[0x1136 - 0x10b5];
    char region[0x1177 - 0x1136];
    char postalCode[0x11b8 - 0x1177];
    char country[0x1239 - 0x11b8];
    char orgName[0x133a - 0x1239];
    char orgUnit1[0x13bb - 0x133a];
    char orgUnit2[0x143c - 0x13bb];
    char orgUnit3[0x14bd - 0x143c];
    char orgUnit4[0x15a8 - 0x14bd];
    char *value;
};

struct VCParser {
    char pad0[0x2014];
    struct VCParseResult result;
    char pad35c0[0x40e0 - 0x35c0];
    unsigned char *keyFilter;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_CreateEvnt(void *dest, const char *name, void **gcf) __asm__("FUN_08048ab8");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_FreeFV(void *list) __asm__("FUN_080484b4");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendStringListFV(void *list, const char *s) __asm__("FUN_08046a3c");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int VCardToken_toStr(int v, const char **out) __asm__("FUN_080626fc");
int VCardProperty_toStr(int v, const char **out) __asm__("FUN_08062718");
int DA_Append_VCProperty_ParamList(struct DataAccess *m, unsigned int type, void *data, struct VCParseResult *res,
                                   void *gcf) __asm__("FUN_08067eb8");

extern const char msg_noEventDest[] __asm__("s_0826d038");
extern const char msg_badType[] __asm__("s_0826d07c");
extern const char msg_badKey[] __asm__("s_0826d0bc");
extern const char msg_noParser[] __asm__("s_0826d0fc");
extern const char msg_noResult[] __asm__("s_0826d140");
extern const char msg_typeString[] __asm__("s_0826d184");
extern const char msg_keyString[] __asm__("s_0826d1e0");
extern const char str_evDeviceData[] __asm__("s_0826d23c");
extern const char msg_createEvnt[] __asm__("s_0826d258");
extern const char id_value[] __asm__("s_0826d2a0");
extern const char msg_initList[] __asm__("s_0826d2a8");
extern const char id_type[] __asm__("s_0826d2f0");
extern const char msg_appendType[] __asm__("s_0826d2f8");
extern const char id_complete[] __asm__("s_0826d354");
extern const char msg_appendComplete[] __asm__("s_0826d360");
extern const char id_key[] __asm__("d_0826d3bc");
extern const char msg_appendKey[] __asm__("s_0826d3c0");
extern const char msg_paramList[] __asm__("s_0826d41c");
extern const char msg_appendList[] __asm__("s_0826d478");
extern const char str_confidential[] __asm__("s_0826d4d4");
extern const char str_private[] __asm__("s_0826d4e4");
extern const char str_public[] __asm__("s_0826d4ec");
extern const char msg_postOffice[] __asm__("s_0826d4f4");
extern const char msg_extendAdr[] __asm__("s_0826d538");
extern const char msg_street[] __asm__("s_0826d57c");
extern const char msg_locality[] __asm__("s_0826d5bc");
extern const char msg_region[] __asm__("s_0826d5fc");
extern const char msg_postalCode[] __asm__("s_0826d63c");
extern const char msg_country[] __asm__("s_0826d680");
extern const char msg_orgName[] __asm__("s_0826d6c0");
extern const char msg_orgUnit1[] __asm__("s_0826d700");
extern const char msg_orgUnit2[] __asm__("s_0826d744");
extern const char msg_orgUnit3[] __asm__("s_0826d788");
extern const char msg_orgUnit4[] __asm__("s_0826d7cc");
extern const char msg_appendFV[] __asm__("s_0826d810");
extern const char msg_sendFailed[] __asm__("s_0826d868");

int DataAccess_DeviceData_VCEntryEvent(struct DataAccess *m, void *data, unsigned int type, unsigned int key,
                                       int complete, int unused, struct VCParser *parser) __asm__("FUN_08068744");

int DataAccess_DeviceData_VCEntryEvent(struct DataAccess *m, void *data, unsigned int type, unsigned int key,
                                       int complete, int unused, struct VCParser *parser)
{
    int ret = 0;
    const char *typeStr = 0;
    const char *keyStr = 0;
    void *gcf = 0;
    void *list = 0;
    struct VCParseResult *res;
    int send = 1;
    unsigned char *filter;

    if (m == 0 || m->owner == 0)
        ret = 1;
    else if (m->eventDest == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEventDest);
    } else if (type > 3) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (key > 40) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badKey);
    } else if (parser == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noParser);
    } else if (&parser->result == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noResult);
    } else if (VCardToken_toStr(type, &typeStr) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_typeString);
    } else if (VCardProperty_toStr(key, &keyStr) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_keyString);
    } else if (filter = parser->keyFilter, filter[key] != 0) {
        if (GCFStruct_CreateEvnt(m->eventDest, str_evDeviceData, &gcf) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_createEvnt);
        } else {
            res = &parser->result;
            if (GCFStruct_InitListFV(&list, id_value) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_initList);
            }
            if (GCFStruct_AppendStringFV(gcf, id_type, typeStr) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_appendType);
                GCFStruct_FreeGCFStruct(gcf);
            }
            if (GCFStruct_AppendIntFV(gcf, id_complete, complete) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_appendComplete);
                GCFStruct_FreeGCFStruct(gcf);
            }
            if (GCFStruct_AppendStringFV(gcf, id_key, keyStr) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_appendKey);
                GCFStruct_FreeGCFStruct(gcf);
            }
            if (DA_Append_VCProperty_ParamList(m, type, data, res, gcf) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_paramList);
            }
            switch (key) {
            case 2:
                if (GCFStruct_AppendStringListFV(list, res->bday) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_appendList);
                }
                break;
            case 3:
                if (GCFStruct_AppendStringListFV(list, res->name0) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_appendList);
                }
                if (GCFStruct_AppendStringListFV(list, res->name1) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_appendList);
                }
                if (GCFStruct_AppendStringListFV(list, res->name2) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_appendList);
                }
                if (GCFStruct_AppendStringListFV(list, res->name3) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_appendList);
                }
                if (GCFStruct_AppendStringListFV(list, res->name4) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_appendList);
                }
                break;
            case 4:
                if (GCFStruct_AppendStringListFV(list, res->tel) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_appendList);
                }
                break;
            case 6:
                if (res->enc0 == 1 || res->enc1 == 1 || res->enc2 == 1) {
                    if (GCFStruct_AppendStringListFV(list, res->value) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_appendList);
                    }
                } else {
                    if (GCFStruct_AppendStringListFV(list, res->fn0) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_appendList);
                    }
                    if (GCFStruct_AppendStringListFV(list, res->fn1) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_appendList);
                    }
                    if (GCFStruct_AppendStringListFV(list, res->fn2) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_appendList);
                    }
                    if (GCFStruct_AppendStringListFV(list, res->fn3) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_appendList);
                    }
                    if (GCFStruct_AppendStringListFV(list, res->fn4) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_appendList);
                    }
                }
                break;
            case 7:
            case 8:
                if (res->cls == 3) {
                    if (GCFStruct_AppendStringListFV(list, str_confidential) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_appendList);
                    }
                } else if (res->cls == 2) {
                    if (GCFStruct_AppendStringListFV(list, str_private) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_appendList);
                    }
                } else if (res->cls == 1) {
                    if (GCFStruct_AppendStringListFV(list, str_public) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_appendList);
                    }
                }
                break;
            case 10:
                if (GCFStruct_AppendStringListFV(list, res->postOffice) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_postOffice);
                }
                if (GCFStruct_AppendStringListFV(list, res->extendAdr) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_extendAdr);
                }
                if (GCFStruct_AppendStringListFV(list, res->street) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_street);
                }
                if (GCFStruct_AppendStringListFV(list, res->locality) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_locality);
                }
                if (GCFStruct_AppendStringListFV(list, res->region) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_region);
                }
                if (GCFStruct_AppendStringListFV(list, res->postalCode) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_postalCode);
                }
                if (GCFStruct_AppendStringListFV(list, res->country) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_country);
                }
                break;
            case 12:
                if (GCFStruct_AppendStringListFV(list, res->orgName) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_orgName);
                }
                if (GCFStruct_AppendStringListFV(list, res->orgUnit1) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_orgUnit1);
                }
                if (GCFStruct_AppendStringListFV(list, res->orgUnit2) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_orgUnit2);
                }
                if (GCFStruct_AppendStringListFV(list, res->orgUnit3) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_orgUnit3);
                }
                if (GCFStruct_AppendStringListFV(list, res->orgUnit4) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_orgUnit4);
                }
                break;
            case 14:
                if (GCFStruct_AppendStringListFV(list, res->note) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_appendList);
                }
                break;
            case 5: case 9: case 11: case 13: case 15: case 16: case 17: case 18: case 19: case 20: case 21:
            case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 31: case 32:
            case 33: case 34: case 35: case 36:
                if (GCFStruct_AppendStringListFV(list, res->value) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_appendList);
                }
                break;
            }
            if (GCFStruct_AppendFV(gcf, list) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_appendFV);
                GCFStruct_FreeFV(list);
            }
            if (send == 1) {
                if (CDispatcher_SendGCFStruct2Router(m->owner, gcf) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_sendFailed);
                    GCFStruct_FreeGCFStruct(gcf);
                }
            } else {
                GCFStruct_FreeGCFStruct(gcf);
            }
        }
    }
    return ret;
}
