#include "mmeint.h"
#include "xml.h"

struct mss_probe_info {
    const char *mountpath;
    int slottype;
};

struct xml_node *load_xmlinfodoc(const char *mountpath);
int bfs_getCapabilities(void *mss, uint64_t msid, uint64_t *caps);
int mss_fsrecurse_sync(struct sync_ctx *c, unsigned pass);

int mss_mediafs_probe(void *mss, struct mss_probe_info *info, int **res)
{
    struct xml_node *x;
    const char *v;
    int rating;
    int t;

    t = info->slottype;
    if (t != 4 && t != 0)
        return 0;
    x = load_xmlinfodoc(info->mountpath);
    if (x == NULL)
        return 0;
    v = xmlgetdocfield(x, "media/device");
    if (verbose > 0)
        MME_LOG(5, "mss_mediafs_probe", 63, 1, "Found device '%s' for path '%s'.", v ? v : "<null>", info->mountpath);
    if (v == NULL)
        rating = 0;
    else if (strcmp("PlaysForSure", v) == 0) {
        **res = 20;
        rating = 80;
    } else if (strcmp("UPnP", v) == 0) {
        **res = 21;
        rating = 80;
    } else {
        rating = 0;
    }
    xmldestroy(x);
    if (verbose > 0)
        MME_LOG(5, "mss_mediafs_probe", 77, 1, "Returning rating of %d.", rating);
    return rating;
}

int mss_mediafs_getid(void *mss, const char *mountpath, char *buf, unsigned size)
{
    struct xml_node *x;
    const char *v;

    x = load_xmlinfodoc(mountpath);
    if (x == NULL)
        return -1;
    v = xmlgetdocfield(x, "media/serial");
    if (v != NULL && *v != '\0') {
        memccpy(buf, v, 0, size - 1);
        buf[size - 1] = '\0';
    } else {
        strcpy(buf, "0");
    }
    xmldestroy(x);
    return 1;
}

int mss_mediafs_getname(struct sync_ctx *c, char *buf)
{
    struct xml_node *x;
    const char *v;

    x = load_xmlinfodoc(c->mountpath);
    if (x == NULL)
        return -1;
    v = xmlgetdocfield(x, "media/name");
    if (v != NULL && *v != '\0')
        strcpy(buf, v);
    else
        *buf = '\0';
    xmldestroy(x);
    return 1;
}

int mss_mediafs_iswritable(void)
{
    return 0;
}

int mss_mediafs_getCapabilities(void *mss, uint64_t msid, uint64_t *caps)
{
    bfs_getCapabilities(mss, msid, caps);
    *caps |= 0x20;
    return 1;
}

int mss_mediafs_isMediaStoreSupported(struct sync_ctx *c)
{
    struct xml_node *x;
    const char *v;

    x = load_xmlinfodoc(c->mountpath);
    if (x == NULL)
        return -1;
    v = xmlgetdocfield(x, "media/NotSupported");
    xmldestroy(x);
    if (v == NULL)
        return 1;
    return 0;
}

int mss_mediafs_syncfiles(struct sync_ctx *c, unsigned pass)
{
    int rc;

    rc = mss_mediafs_isMediaStoreSupported(c);
    if (rc == -1)
        return 6;
    if (rc == 0)
        return 4;
    return mss_fsrecurse_sync(c, pass);
}
