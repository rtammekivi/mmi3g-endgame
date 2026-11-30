/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_InitListFV(void **list, const char *ident) __asm__("FUN_08048738");
int GCFStruct_AppendIdentListFV(void *list, const char *ident) __asm__("FUN_08047388");
int GCFStruct_AppendFV(void *gcf, void *fv) __asm__("FUN_080471ac");

extern const char msg_badResp[] __asm__("s_082ddfbc");
extern const char msg_badName[] __asm__("s_082de004");
extern const char msg_initList[] __asm__("s_082de04c");
extern const char str_pbME[] __asm__("s_082de09c");
extern const char str_pbSM[] __asm__("s_082de0a8");
extern const char str_pbLD[] __asm__("s_082de0b4");
extern const char str_pbDC[] __asm__("s_082de0c0");
extern const char str_pbFD[] __asm__("s_082de0cc");
extern const char str_pbEN[] __asm__("s_082de0d8");
extern const char str_pbRC[] __asm__("s_082de0e4");
extern const char str_pbAP[] __asm__("s_082de0f0");
extern const char str_pbMC[] __asm__("s_082de0fc");
extern const char str_pbON[] __asm__("s_082de108");
extern const char str_pbTA[] __asm__("s_082de114");
extern const char msg_appendIdent[] __asm__("s_082de120");
extern const char msg_appendFV[] __asm__("s_082de178");

int DataAccess_GcfAppend_PbTypeList(struct DataAccess *m, void *pRespGCFStruct, const char *pPbTypeListName,
                                    int enable, unsigned int types) __asm__("FUN_080bd518");

int DataAccess_GcfAppend_PbTypeList(struct DataAccess *m, void *pRespGCFStruct, const char *pPbTypeListName,
                                    int enable, unsigned int types)
{
    const char *str = 0;
    int ret = 0;
    void *list = 0;
    unsigned int i;
    unsigned int bit;

    if (m == 0 || m->owner == 0)
        ;
    else if (pRespGCFStruct == 0)
        CDispatcher_SendError2Router(m->owner, msg_badResp);
    else if (pPbTypeListName == 0)
        CDispatcher_SendError2Router(m->owner, msg_badName);
    else if (GCFStruct_InitListFV(&list, pPbTypeListName) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_initList);
    } else {
        if (enable != 0) {
            for (i = 0; i < 26; i++) {
                bit = types & 1 << i;
                if (bit != 0) {
                    switch (bit) {
                    case 0x1:
                        str = str_pbSM;
                        break;
                    case 0x2:
                        str = str_pbME;
                        break;
                    case 0x4:
                        str = str_pbLD;
                        break;
                    case 0x8:
                        str = str_pbDC;
                        break;
                    case 0x10:
                        str = str_pbMC;
                        break;
                    case 0x20:
                        str = str_pbRC;
                        break;
                    case 0x40:
                        break;
                    case 0x80:
                        str = str_pbON;
                        break;
                    case 0x100:
                        str = str_pbFD;
                        break;
                    case 0x200:
                        str = str_pbEN;
                        break;
                    case 0x400:
                        str = str_pbTA;
                        break;
                    case 0x800:
                        str = str_pbAP;
                        break;
                    case 0x10000:
                        str = str_pbME;
                        break;
                    case 0x20000:
                        str = str_pbRC;
                        break;
                    case 0x40000:
                        str = str_pbDC;
                        break;
                    case 0x80000:
                        str = str_pbMC;
                        break;
                    case 0x100000:
                        str = 0;
                        break;
                    case 0x200000:
                        str = str_pbSM;
                        break;
                    case 0x400000:
                        str = 0;
                        break;
                    case 0x800000:
                        str = 0;
                        break;
                    case 0x1000000:
                        str = 0;
                        break;
                    case 0x2000000:
                        str = 0;
                        break;
                    default:
                        str = 0;
                        break;
                    }
                    if (str != 0) {
                        if (GCFStruct_AppendIdentListFV(list, str) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(m->owner, msg_appendIdent);
                        }
                    }
                }
            }
        }
        if (GCFStruct_AppendFV(pRespGCFStruct, list) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_appendFV);
            ret = 1;
        }
    }
    return ret;
}
