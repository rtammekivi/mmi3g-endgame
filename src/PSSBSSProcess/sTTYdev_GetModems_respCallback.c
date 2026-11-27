/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfNode {
    struct GcfNode *next;
    char pad4[0x14 - 4];
    struct GcfNode *value;
};

struct GcfMsg {
    char pad0[0x18];
    struct GcfNode *fields;
};

struct TTYdev_Modem {
    char name[28];
    int type;
    int disposition;
};

struct TTYdev_GetModemsCtx {
    void (*cb)(int ok, void *arg, struct TTYdev_Modem *modems, int n);
    void *arg;
};

int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetNextFV4Name(struct GcfNode *root, const char *name, struct GcfNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct GcfNode *node, int *count) __asm__("FUN_080492d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int TTYdev_PhoneCtrlResultToValue(const char *s) __asm__("FUN_0815fcfc");
int TTYdev_ModemTypeToValue(const char *s) __asm__("FUN_0815fd6c");
int TTYdev_ModemDisposToValue(const char *s) __asm__("FUN_0815fdac");
void sTTYdev_GetModems_respCallback(struct GcfMsg *msg, struct TTYdev_GetModemsCtx *ctx) __asm__("FUN_0815f380");

extern const char str_result[] __asm__("s_08351470");
extern const char str_modemName[] __asm__("s_08351478");
extern const char str_modemType[] __asm__("s_08351484");
extern const char str_modemDisposition[] __asm__("s_08351490");

void sTTYdev_GetModems_respCallback(struct GcfMsg *msg, struct TTYdev_GetModemsCtx *ctx)
{
    const char *result = 0;
    struct GcfNode *names = 0;
    int n;
    struct GcfNode *types = 0;
    int ntypes;
    struct GcfNode *disps = 0;
    int ndisps;
    struct TTYdev_Modem *modems = 0;
    struct TTYdev_Modem *m;
    int res = 5;
    int i;

    if (GCFStruct_GetIdentifier(msg, str_result, &result) == 0
        && GCFStruct_GetNextFV4Name(msg->fields, str_modemName, &names) == 0
        && GCFStruct_CountListElements(names, &n) == 0
        && GCFStruct_GetNextFV4Name(msg->fields, str_modemType, &types) == 0
        && GCFStruct_CountListElements(types, &ntypes) == 0
        && GCFStruct_GetNextFV4Name(msg->fields, str_modemDisposition, &disps) == 0
        && GCFStruct_CountListElements(disps, &ndisps) == 0
        && n == ntypes && n == ndisps
        && (modems = internStarRec_PAL_calloc(n, sizeof(struct TTYdev_Modem))) != 0
        && (res = TTYdev_PhoneCtrlResultToValue(result)) == 1) {
        for (i = 0; i < n; i++) {
            m = &modems[i];
            StarRec_PAL_strncpy(m->name, (const char *)names->value->value, 25);
            m->type = TTYdev_ModemTypeToValue((const char *)types->value->value);
            m->disposition = TTYdev_ModemDisposToValue((const char *)disps->value->value);
            names->value = names->value->next;
            types->value = types->value->next;
            disps->value = disps->value->next;
        }
    }
    ctx->cb(res == 1, ctx->arg, modems, n);
    if (modems != 0)
        internStarRec_PAL_free(modems);
    internStarRec_PAL_free(ctx);
}
