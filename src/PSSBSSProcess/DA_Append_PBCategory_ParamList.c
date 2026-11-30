/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
};

struct DA_pbEntry {
    char pad000[0x144];
    unsigned int category;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendStringListFV(void *list, const char *s) __asm__("FUN_08046a3c");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_FreeFV(void *fv) __asm__("FUN_080484b4");

extern const char msg_badEvent[] __asm__("s_0826daf8");
extern const char key_param[] __asm__("s_0826ce70");
extern const char msg_initList[] __asm__("s_0826db40");
extern const char str_work[] __asm__("s_0826ce84");
extern const char str_home[] __asm__("s_0826ce8c");
extern const char str_cell[] __asm__("s_0826ce98");
extern const char str_fax[] __asm__("d_0826cec0");
extern const char str_pager[] __asm__("s_0826cea0");
extern const char str_car[] __asm__("d_0826ceb4");
extern const char str_pref[] __asm__("s_0826ce7c");
extern const char str_voice[] __asm__("s_0826ceb8");

int DA_Append_PBCategory_ParamList(struct DataAccess *da, void *unused, int type, struct DA_pbEntry *entry,
                                   void *pEventGCFStruct) __asm__("FUN_080696b8");

int DA_Append_PBCategory_ParamList(struct DataAccess *da, void *unused, int type, struct DA_pbEntry *entry,
                                   void *pEventGCFStruct)
{
    int ret = 0;
    void *list = 0;

    if (da != 0) {
        if (da->owner == 0)
            ret = 1;
        else if (pEventGCFStruct == 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_badEvent);
        } else if (GCFStruct_InitListFV(&list, key_param) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_initList);
        } else if (entry != 0) {
            if (type == 5) {
            switch (entry->category) {
            case 0:
                if (GCFStruct_AppendStringListFV(list, str_work) != 0)
                    ret = 1;
                if (GCFStruct_AppendStringListFV(list, str_voice) != 0)
                    ret = 1;
                break;
            case 1:
                if (GCFStruct_AppendStringListFV(list, str_home) != 0)
                    ret = 1;
                if (GCFStruct_AppendStringListFV(list, str_voice) != 0)
                    ret = 1;
                break;
            case 3:
                if (GCFStruct_AppendStringListFV(list, str_cell) != 0)
                    ret = 1;
                if (GCFStruct_AppendStringListFV(list, str_voice) != 0)
                    ret = 1;
                break;
            case 4:
                if (GCFStruct_AppendStringListFV(list, str_fax) != 0)
                    ret = 1;
                break;
            case 5:
                if (GCFStruct_AppendStringListFV(list, str_pager) != 0)
                    ret = 1;
                if (GCFStruct_AppendStringListFV(list, str_voice) != 0)
                    ret = 1;
                break;
            case 6:
                if (GCFStruct_AppendStringListFV(list, str_car) != 0)
                    ret = 1;
                if (GCFStruct_AppendStringListFV(list, str_voice) != 0)
                    ret = 1;
                break;
            case 2:
            case 9:
                if (GCFStruct_AppendStringListFV(list, str_pref) != 0)
                    ret = 1;
                if (GCFStruct_AppendStringListFV(list, str_voice) != 0)
                    ret = 1;
                break;
            }
            }
        }
    }
    if (GCFStruct_AppendFV(pEventGCFStruct, list) != 0) {
        ret = 1;
        GCFStruct_FreeFV(list);
    }
    return ret;
}
