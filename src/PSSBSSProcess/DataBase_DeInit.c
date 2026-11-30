/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DB_plugin {
    int f00;
    int f04;
    int (*fpDeInitFunc)(void);
    int f0c;
};

struct DB_pluginTable {
    int f00;
    int f04;
    struct DB_plugin *plugins;
};

struct DataBase {
    int f00;
    void *buf;
    void *owner;
    struct DB_pluginTable *pluginTable;
    void *gcfMsgMgr;
};

extern const char msg_msgMgr[] __asm__("s_082c410c");
extern const char msg_deInit[] __asm__("s_082c4150");
extern const char msg_close[] __asm__("s_082c4184");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFMsgMgr_DeInit(void **m) __asm__("FUN_08046d68");
int sDataBase_CloseDB(struct DataBase *db) __asm__("FUN_080a5228");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

int DataBase_DeInit(struct DataBase **pdb) __asm__("FUN_080a527c");

int DataBase_DeInit(struct DataBase **pdb)
{
    int ret = 0;
    struct DataBase *db;
    struct DB_plugin *plugin;

    if (pdb == 0 || (db = *pdb) == 0)
        ret = 1;
    else {
        if (db->gcfMsgMgr != 0 && GCFMsgMgr_DeInit(&db->gcfMsgMgr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(db->owner, msg_msgMgr);
        }
        if (db->pluginTable != 0) {
            plugin = db->pluginTable->plugins;
            while (plugin != 0) {
                if (plugin->fpDeInitFunc != 0) {
                    if (plugin->fpDeInitFunc() != 0) {
                        ret = 1;
                        plugin = 0;
                        CDispatcher_SendError2Router(db->owner, msg_deInit);
                    } else
                        plugin++;
                } else
                    plugin = 0;
            }
        }
        if (sDataBase_CloseDB(db) == 1) {
            ret = 1;
            CDispatcher_SendError2Router(db->owner, msg_close);
        }
        if (db->buf != 0)
            internStarRec_PAL_free(db->buf);
        internStarRec_PAL_free(*pdb);
        *pdb = 0;
    }
    return ret;
}
