/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataBase_Plugin {
    int id;
    void *init;
    void *deinit;
    void *exec;
};

struct DataBase_Cfg {
    char pad00[8];
    struct DataBase_Plugin *plugins;
};

struct DataBase {
    char pad00[12];
    struct DataBase_Cfg *cfg;
};

int sDataBase_GetPlugin(struct DataBase *db, int id, struct DataBase_Plugin **out) __asm__("FUN_080c1094");

int sDataBase_GetPlugin(struct DataBase *db, int id, struct DataBase_Plugin **out)
{
    int ret = 1;
    struct DataBase_Plugin *p;

    if (db != 0 && out != 0) {
        p = db->cfg->plugins;
        while (p != 0) {
            if (p->id == id) {
                *out = p;
                ret = 0;
                p = 0;
            } else
                p++;
        }
    }
    return ret;
}
