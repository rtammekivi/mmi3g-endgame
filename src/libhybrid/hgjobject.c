typedef struct HGObject {
    void *ctx;
    void (*destroy)(void *o);
} HGObject;

extern void hgContextRetain(void *ctx);
extern int hgAppendCmds(void *ctx, const int *data);
extern int hgReplaceCmds(void *ctx, const int *data, const int *repl);
extern void hgCmdMark(void *ctx);
extern void hgCmdRewind(void *ctx);
extern void hgOutOfMemory(void *ctx);
extern void hgNativeProxyFinalize(void *o);

int hgObjectInit(HGObject *o, int type, int a, void (*destroy)(void *), void *ctx)
{
    int cmd[2];

    o->destroy = destroy;
    o->ctx = ctx;
    hgContextRetain(ctx);
    cmd[0] = a << 4 | type << 18 | 1;
    cmd[1] = (int)o;
    return hgAppendCmds(ctx, cmd);
}

int hgObjectCreate(HGObject *o, int type, int a, void (*destroy)(void *), void *ctx)
{
    if (hgObjectInit(o, type, a, destroy, ctx))
        return 1;
    hgOutOfMemory(ctx);
    return 0;
}

void hgObjectDone(HGObject *o)
{
}

int hgObjectAbort(HGObject *o)
{
    int cmd[2];
    int r;

    cmd[0] = 5;
    cmd[1] = (int)o;
    r = hgAppendCmds(o->ctx, cmd);
    if (r != 0)
        hgNativeProxyFinalize(o);
    return r;
}

int hgRef(HGObject *owner, HGObject *o)
{
    static const int nop[3] = { 4, 0, 0 };
    int cmd[3];

    if (o == 0)
        return 1;
    cmd[0] = 2;
    cmd[1] = (int)owner;
    cmd[2] = (int)o;
    if (hgAppendCmds(owner->ctx, cmd))
        return 1;
    cmd[0] = 3;
    return hgReplaceCmds(owner->ctx, cmd, nop);
}

int hgUnref(HGObject *owner, HGObject *o)
{
    static const int nop[3] = { 4, 0, 0 };
    int cmd[3];

    if (o == 0)
        return 1;
    cmd[0] = 3;
    cmd[1] = (int)owner;
    cmd[2] = (int)o;
    if (hgAppendCmds(owner->ctx, cmd))
        return 1;
    cmd[0] = 2;
    return hgReplaceCmds(owner->ctx, cmd, nop);
}

int hgRefRemoveAll(HGObject *owner, HGObject **objs, int n)
{
    int i;

    hgCmdMark(owner->ctx);
    for (i = 0; i < n; i++)
        if (!hgUnref(owner, objs[i])) {
            hgCmdRewind(owner->ctx);
            return 0;
        }
    return 1;
}

int hgObjectReplace(HGObject *owner, HGObject *old, HGObject *o)
{
    if (old != 0 && !hgUnref(owner, old))
        return 0;
    if (o != 0 && !hgRef(owner, o)) {
        if (old != 0)
            hgRef(owner, old);
        return 0;
    }
    return 1;
}

int hgRefAdd(HGObject *owner, HGObject *o)
{
    if (hgRef(owner, o))
        return 1;
    hgOutOfMemory(owner->ctx);
    return 0;
}

int hgRefRemove(HGObject *owner, HGObject *o)
{
    if (hgUnref(owner, o))
        return 1;
    hgOutOfMemory(owner->ctx);
    return 0;
}
