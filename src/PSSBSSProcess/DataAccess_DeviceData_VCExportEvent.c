/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceData {
    void *owner;
    char pad04[0x38 - 0x04];
    const char *evDest;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int BssOppclient_toStr(int v, const char **out) __asm__("FUN_0806268c");

int DataAccess_DeviceData_VCExportEvent(struct DeviceData *d, int result) __asm__("FUN_080c0874");

extern const char msg_veNoDest[] __asm__("s_082e1c04");
extern const char msg_veToStr[] __asm__("s_082e1c48");
extern const char ev_exportVcard[] __asm__("s_082e1cac");
extern const char msg_veCreate[] __asm__("s_082e1cc8");
extern const char id_result[] __asm__("s_082e1d10");
extern const char msg_veAppend[] __asm__("s_082e1d18");
extern const char msg_veSend[] __asm__("s_082e1d6c");

int DataAccess_DeviceData_VCExportEvent(struct DeviceData *d, int result)
{
    int ret = 0;
    void *ev = 0;
    const char *str = 0;

    ret = 1;
    if (d != 0 && d->owner != 0) {
        if (d->evDest == 0)
            CDispatcher_SendError2Router(d->owner, msg_veNoDest);
        else if (BssOppclient_toStr(result, &str) == 1) {
            __asm__ ("" : "+r" (ret));
            ret = 1;
            CDispatcher_SendError2Router(d->owner, msg_veToStr);
        } else if (GCFStruct_CreateEvnt(d->evDest, ev_exportVcard, &ev) != 0) {
            __asm__ ("" : "+r" (ret));
            ret = 1;
            CDispatcher_SendError2Router(d->owner, msg_veCreate);
        } else {
            if (GCFStruct_AppendIdentFV(ev, id_result, str) != 0)
                CDispatcher_SendError2Router(d->owner, msg_veAppend);
            ret = 0;
            if (CDispatcher_SendGCFStruct2Router(d->owner, ev) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(d->owner, msg_veSend);
                GCFStruct_FreeGCFStruct(ev);
            }
        }
    }
    return ret;
}
