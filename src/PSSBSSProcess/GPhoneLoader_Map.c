/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneLoaderMap {
    int value;
    const char *name;
    void *arg;
};

extern struct GPhoneLoaderMap loader_vendors[] __asm__("d_083a0907+70221");

int GPhoneLoader_MapVendor(int key, struct GPhoneLoaderMap **out) __asm__("FUN_081631a8");
int GPhoneLoader_MapModel(int key, struct GPhoneLoaderMap *in, void **out) __asm__("FUN_081631c0");
int GPhoneLoader_MapRevision(int key, struct GPhoneLoaderMap *in, void **out) __asm__("FUN_08163214");
int GPhoneLoader_MapHandler(int key, struct GPhoneLoaderMap *in, void **out) __asm__("FUN_08163268");
int GPhoneLoader_Run(int *ids, void *arg) __asm__("FUN_081632bc");

int GPhoneLoader_MapVendor(int key, struct GPhoneLoaderMap **out)
{
    *out = loader_vendors;
    return 0;
}

int GPhoneLoader_MapModel(int key, struct GPhoneLoaderMap *in, void **out)
{
    int ret = 0;
    int i = 0;

    if (in == 0) {
        ret = -1;
    } else {
        while (in[i].name != 0) {
            if (key == in[i].value) {
                *out = in[i].arg;
                break;
            }
            i++;
        }
        if (in[i].name == 0) {
            *out = in[i].arg;
            if (key != 0)
                ret = -2;
        }
    }
    if (ret != 0)
        *out = 0;
    return ret;
}

int GPhoneLoader_MapRevision(int key, struct GPhoneLoaderMap *in, void **out)
{
    int ret = 0;
    int i = 0;

    if (in == 0) {
        ret = -1;
    } else {
        while (in[i].name != 0) {
            if (key == in[i].value) {
                *out = in[i].arg;
                break;
            }
            i++;
        }
        if (in[i].name == 0) {
            *out = in[i].arg;
            if (key != 0)
                ret = -2;
        }
    }
    if (ret != 0)
        *out = 0;
    return ret;
}

int GPhoneLoader_MapHandler(int key, struct GPhoneLoaderMap *in, void **out)
{
    int ret = 0;
    int i = 0;

    if (in == 0) {
        ret = -1;
    } else {
        while (in[i].name != 0) {
            if (key == in[i].value) {
                *out = in[i].arg;
                break;
            }
            i++;
        }
        if (in[i].name == 0) {
            *out = in[i].arg;
            if (key != 0)
                ret = -2;
        }
    }
    if (ret != 0)
        *out = 0;
    return ret;
}

int GPhoneLoader_Run(int *ids, void *arg)
{
    struct GPhoneLoaderMap *vendors;
    struct GPhoneLoaderMap *models;
    struct GPhoneLoaderMap *revisions;
    void (*handler)(void *);
    int ret = 0;

    GPhoneLoader_MapVendor(0, &vendors);
    GPhoneLoader_MapModel(ids[0], vendors, (void **)&models);
    GPhoneLoader_MapRevision(ids[1], models, (void **)&revisions);
    GPhoneLoader_MapHandler(ids[2], revisions, (void **)&handler);
    if (handler != 0)
        handler(arg);
    else
        ret = -1;
    return ret;
}
