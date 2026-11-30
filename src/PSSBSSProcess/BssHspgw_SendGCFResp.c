/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssHspgw {
    void *owner;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");

int BssHspgw_SendGCFResp(struct BssHspgw *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081b8108");

int BssHspgw_SendGCFResp(struct BssHspgw *p, void *gcf, const char *ident, const char *value)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || ident == 0 || value == 0)
        err = 1;
    else {
        if (GCFStruct_AppendIdentFV(gcf, ident, value) != 0)
            err = 1;
        if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0)
            err = 1;
    }
    if (err != 0)
        GCFStruct_FreeGCFStruct(gcf);
    return err;
}
