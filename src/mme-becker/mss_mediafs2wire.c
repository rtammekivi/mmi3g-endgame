#include "mmeint.h"
#include "xml.h"

struct mss_probe_info {
    const char *mountpath;
    int slottype;
};

struct xml_node *load_xmlinfodoc(const char *mountpath);
int bfs_getCapabilities(void *db, uint64_t msid, uint64_t *caps);
int qdb_rows(void *res);
int qdb_freeresult(void *res);
int access(const char *path, int mode);
void *qdb_cell(void *res, int row, int col);

int mss_mediafs2wire_probe(void *mss, struct mss_probe_info *info, int **res)
{
    struct xml_node *x;
    const char *v;
    int rating;
    int t;

    t = info->slottype;
    if (t != 4 && t != 7 && t != 0 && (t != 9 || access("/HBpersistence/a2dp_avrcp", 0) != 0))
        return 0;
    x = load_xmlinfodoc(info->mountpath);
    if (x == NULL)
        return 0;
    v = xmlgetdocfield(x, "media/device");
    if (verbose > 0)
        MME_LOG(5, "mss_mediafs2wire_probe", 66, 1, "Found device '%s' for path '%s'.", v ? v : "<null>", info->mountpath);
    if (v == NULL) {
        rating = 0;
    } else if (strcmp("HBExtDrive", v) == 0) {
        v = xmlgetdocfield(x, "media/type");
        if (v == NULL) {
            rating = 0;
        } else if (strcmp(v, "VCD") == 0) {
            **res = 4;
            rating = 79;
        } else if (strcmp(v, "AUDIOCD") == 0) {
            **res = 1;
            rating = 79;
        } else if (strcmp(v, "FS") == 0) {
            **res = 2;
            rating = 79;
        } else if (strcmp(v, "DVDAUDIO") == 0) {
            **res = 3;
            rating = 79;
        } else if (strcmp(v, "DVDVIDEO") == 0) {
            **res = 6;
            rating = 79;
        } else {
            **res = 2;
            rating = 79;
        }
    } else if (strcmp("SHINWA", v) == 0) {
        **res = 2;
        rating = 79;
    } else if (strcmp("AVRCP", v) == 0 && access("/HBpersistence/a2dp_avrcp", 0) == 0) {
        **res = 12;
        rating = 79;
    } else {
        rating = 0;
    }
    xmldestroy(x);
    if (verbose > 0)
        MME_LOG(5, "mss_mediafs2wire_probe", 104, 1, "Returning rating of %d.", rating);
    return rating;
}

int mss_mediafs2wire_getid(void *mss, const char *mountpath, char *buf, unsigned size)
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

int mss_mediafs2wire_getname(struct sync_ctx *c, char *buf)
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

int mss_mediafs2wire_iswritable(void)
{
    return 0;
}

int mss_mediafs2wire_getCapabilities(void *db, uint64_t msid, uint64_t *caps)
{
    struct sql_arg args[1];
    void *res;
    struct xml_node *x;
    const char *v;
    char shinwa;
    char hbext;
    char avrcp;

    res = NULL;
    x = NULL;
    shinwa = 0;
    hbext = 0;
    avrcp = 0;
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &msid;
    if (sql_exec(db, 0x13c, "SELECT mountpath  FROM mediastores WHERE msid=?1;", args, 1, &res) != -1
        && qdb_rows(res) == 1
        && (x = load_xmlinfodoc(qdb_cell(res, 0, 0))) != NULL
        && (v = xmlgetdocfield(x, "media/device")) != NULL) {
        shinwa = !strcmp("SHINWA", v);
        hbext = !strcmp("HBExtDrive", v);
        avrcp = !strcmp("AVRCP", v);
    }
    if (res != NULL)
        qdb_freeresult(res);
    if (x != NULL)
        xmldestroy(x);
    bfs_getCapabilities(db, msid, caps);
    *caps |= 0x40;
    if (!shinwa)
        *caps |= 0x880;
    else
        *caps |= 0x10000;
    if (hbext || avrcp)
        *caps |= 0x400;
    *caps |= 0x300;
    return 0;
}

const char *mss_mediafs2wire_getgraphtype(void)
{
    return "mediafs_2wire";
}
