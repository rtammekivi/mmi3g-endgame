struct ms_ident {
    const char *path;
    int slottype;
};

struct mss_plugin {
    const char *name;
    int version;
    int (*init)(void);
    int (*probe)(void *mss, struct ms_ident *info, int **storagetype);
    int (*getid)(void *mss, void *dev, char *id, int size);
    int (*getname)(void *mss, char *name);
    int (*mount)(void *mss);
    int (*umount)(void *mss);
    int (*getCapabilities)(void *mss, unsigned long long msid, unsigned long long *caps);
    int (*sync)(void *ms, int stage);
    void *x28;
    const char *(*getgraphtype)(void);
    void *x30;
};

void *memccpy(void *d, const void *s, int c, unsigned n);
char *strcpy(char *d, const char *s);
int mss_bluetooth_init(void);
int mss_bluetooth_getCapabilities(void *mss, unsigned long long msid, unsigned long long *caps);
int mss_bluetooth_sync(void *ms, int stage);
const char *mss_bluetooth_getgraphtype(void);

extern const struct mss_plugin mme_mss_devb, mme_mss_bfsrecurse, mme_mss_audiocd, mme_mss_dvdvideo, mme_mss_dvdaudio,
    mme_mss_vcd, mme_mss_ipod, mme_mss_mediafs, mme_mss_mediafs2wire, mme_mss_bluetooth, mme_mss_nosync;

static int mss_androidauto_probe(void *mss, struct ms_ident *info, int **storagetype)
{
    if (info->slottype != 10)
        return 0;
    **storagetype = 30;
    return 100;
}

static int mss_androidauto_getid(void *mss, void *dev, char *id, int size)
{
    memccpy(id, "01234 androidauto", 0, size);
    id[size - 1] = 0;
    return 1;
}

static int mss_androidauto_getname(void *mss, char *name)
{
    strcpy(name, "Android Auto");
    return 1;
}

const struct mss_plugin mme_mss_androidauto = {
    "androidauto",
    1,
    mss_bluetooth_init,
    mss_androidauto_probe,
    mss_androidauto_getid,
    mss_androidauto_getname,
    0,
    0,
    mss_bluetooth_getCapabilities,
    mss_bluetooth_sync,
    0,
    mss_bluetooth_getgraphtype,
    0,
};

const struct mss_plugin *const msstable_androidauto[] = {
    &mme_mss_devb,
    &mme_mss_bfsrecurse,
    &mme_mss_audiocd,
    &mme_mss_dvdvideo,
    &mme_mss_dvdaudio,
    &mme_mss_vcd,
    &mme_mss_ipod,
    &mme_mss_mediafs,
    &mme_mss_mediafs2wire,
    &mme_mss_bluetooth,
    &mme_mss_nosync,
    &mme_mss_androidauto,
    0,
};
