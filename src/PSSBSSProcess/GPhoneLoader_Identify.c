/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneLoaderMap {
    int value;
    const char *name;
    int arg;
};

struct GPhoneLoader {
    unsigned int flags;
    char pad04[0x10 - 0x04];
    int manufacturer;
    int model;
    int revision;
};

int FUN_081631a8(int key, struct GPhoneLoaderMap **map) __asm__("FUN_081631a8");
int FUN_081631c0(int key, struct GPhoneLoaderMap *in, struct GPhoneLoaderMap **map) __asm__("FUN_081631c0");
int FUN_08163214(int key, struct GPhoneLoaderMap *in, struct GPhoneLoaderMap **map) __asm__("FUN_08163214");
int FUN_081639d8(const char **s, int *n, const char *name) __asm__("FUN_081639d8");
int FUN_08163b5c(const char **pp, int len, char *buf, int size, int sep) __asm__("FUN_08163b5c");
int FUN_08163a2a(const char **pp, int len, char *buf, int sep) __asm__("FUN_08163a2a");

void GPhoneLoader_Identify(struct GPhoneLoader *l, const char *name) __asm__("FUN_08162bc0");
void GPhoneLoader_OnIdent(struct GPhoneLoader *l, const char **pp, int len) __asm__("FUN_08162cb0");

void GPhoneLoader_Identify(struct GPhoneLoader *l, const char *name)
{
    struct GPhoneLoaderMap *m1;
    const char *s = name;
    int n = 1;
    struct GPhoneLoaderMap *m2;
    struct GPhoneLoaderMap *m3;
    int i;

    FUN_081631a8(0, &m1);
    if (m1 != 0 && l->manufacturer == 0) {
        for (i = 0; m1[i].name != 0; i++)
            if (FUN_081639d8(&s, &n, m1[i].name) != 0)
                l->manufacturer = m1[i].value;
    }
    FUN_081631c0(l->manufacturer, m1, &m2);
    if (m2 != 0 && l->model == 0) {
        for (i = 0; m2[i].name != 0; i++)
            if (FUN_081639d8(&s, &n, m2[i].name) != 0)
                l->model = m2[i].value;
    }
    FUN_08163214(l->model, m2, &m3);
    if (m3 != 0 && l->revision == 0) {
        for (i = 0; m3[i].name != 0; i++)
            if (FUN_081639d8(&s, &n, m3[i].name) != 0)
                l->revision = m3[i].value;
    }
}

void GPhoneLoader_OnIdent(struct GPhoneLoader *l, const char **pp, int len)
{
    char buf[50];
    int more;

    do {
        const char *c = *pp;
        buf[0] = 0;
        if (*c == '"') {
            more = FUN_08163b5c(pp, len, buf, 50, ',');
            GPhoneLoader_Identify(l, buf);
        } else {
            GPhoneLoader_Identify(l, c);
            more = FUN_08163a2a(pp, len, 0, ',');
        }
    } while (more != 0);
}
