struct GdmName {
    const char *name;
    int value;
};

struct GdmList {
    const char *name;
    int n;
    int used;
    struct GdmName **items;
};

struct GdmStrList {
    const char *name;
    int n;
    int used;
    const char **items;
};

struct GdmVar {
    const char *name;
    int type;
    int n_values;
    int n_enums;
    const char **enums;
    int entry;
};

struct GdmCall {
    const char *name;
    int n_fields;
    int fields_used;
    struct GdmName **fields;
    int n_params;
    int params_used;
    struct GdmName **params;
    int timeout;
};

struct GdmDialog {
    const char *name;
    int f4;
    char major;
    char minor;
    char revision;
};

struct GdmDb {
    void *strings;
    void *mem;
    int calls_used;
    int n_calls;
    struct GdmCall **calls;
    int f20;
    int f24;
    int f28;
    int loaded;
    int events_used;
    int n_events;
    const char **events;
    int vars_used;
    int n_vars;
    struct GdmVar **vars;
    int addrs_used;
    int n_addrs;
    struct GdmList **addrs;
    int names_used;
    int n_names;
    struct GdmList **names;
    int cmds_used;
    int n_cmds;
    struct GdmStrList **cmds;
    int ids_used;
    int n_ids;
    struct GdmName **ids;
    int enums_used;
    int n_enums;
    struct GdmName **enums;
    int f120[3];
    int dialogs_used;
    int n_dialogs;
    struct GdmDialog **dialogs;
    int grammars_used;
    int n_grammars;
    struct GdmDialog **grammars;
    char version[6];
    char f162;
    char f163;
    char f164;
    char f165;
    char f166;
    char f167;
    char f168;
    char f169[3];
    char f172;
    char f173;
    char f174[6];
    unsigned char guid[16];
    char guidname[36];
    int grammar;
    int separate;
};

int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_BStrFindBlock(void *bs, int tag, int *size);
int StarRec_BStrBlockSetPos(void *bs, int pos);
int StarRec_BStrReadInt32(void *bs, int *value);
int StarRec_BStrReadChar(void *bs, char *value);
void *mempool_calloc(void *pool);
const char *stringpool_add(void *pool, const char *s);
const char *GdmDb_ReadString(void *strings, void *bs) __asm__("FUN_080e4df8");
int GdmDb_Reserve(void **items, int *n, int index, unsigned int size) __asm__("FUN_080e4e6c");
struct GdmName *GdmDb_AddItem(struct GdmDb *db, struct GdmList *list, const char *name,
                              int value) __asm__("FUN_080e4f14");
