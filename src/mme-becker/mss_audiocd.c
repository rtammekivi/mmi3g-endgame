#include <alloca.h>
#include <fcntl.h>
#include <unistd.h>
#include "mmeint.h"

struct audiocd_slot {
    struct audiocd_slot *next;
    int slottype;
    char *graph;
};

struct mss_probe_info {
    const char *mountpath;
    int slottype;
};

struct mss_graph_info {
    char pad[16];
    int type;
    char pad20[8];
    int slottype;
};

struct audiocd_trackinfo {
    char pad[808];
    unsigned flags;
    char pad812[796];
};

struct mss_sync_target {
    char pad[16];
    uint64_t folderid;
};

struct mss {
    uint64_t msid;
    int pad8[3];
    void **db;
    struct mss_sync_target *target;
};

extern struct audiocd_slot *audiocd_slots __asm__("d_0822b900");

void *xml_get_child(void *node);
void *xml_get_next_sibling(void *node);
const char *xml_get_node_name(void *node);
int xml_get_node_value_string(void *node, const char *name, char *buf, int *len);
int audiocd_trackinfo_get(const char *path, struct audiocd_trackinfo *ti, int flags);
int qdb_rows(void *res);
int qdb_freeresult(void *res);
void *qdb_cell(void *res, int row, int col);
int sync_ms_metadata(struct mss *ms, int flags);
int mmpl_folders_set_synced(void **db, uint64_t msid, int synced, int recursive, uint64_t folderid);

const char *audiocd_graph_get(int type, int slottype) __asm__("FUN_08173dc0");
int mss_audiocd_unused(void) __asm__("FUN_08173e20");

int mss_audiocd_init(void)
{
    char path[200];
    char value[100];
    int len;
    void *node;
    struct audiocd_slot *s;
    struct audiocd_slot *last;
    const char *name;
    char *p;

    len = 0;
    last = audiocd_slots;
    sprintf(path, "RendererOverride/Storage-%d", 1);
    node = conf_get_element(path);
    if (node != NULL) {
        node = xml_get_child(node);
        while (node != NULL) {
            memset(value, 0, 100);
            len = 100;
            s = malloc(12);
            if (s == NULL)
                return 1;
            name = xml_get_node_name(node);
            xml_get_node_value_string(node, NULL, value, &len);
            if (name != NULL && value[0] != '\0') {
                p = strstr(name, "Slot-");
                if (p != NULL && strlen(p) >= strlen("Slot-")) {
                    p += strlen("Slot-");
                    s->slottype = atoi(p);
                }
                if (s->slottype != 0) {
                    s->graph = strdup(value);
                    do {
                        s->next = NULL;
                    } while (0);
                    if (verbose > 1)
                        MME_LOG(5, "mss_audiocd_init", 80, 2, "MSS Audio CD Slottype %d, graph: %s", s->slottype, s->graph);
                    if (last != NULL) {
                        last->next = s;
                        last = s;
                    } else {
                        audiocd_slots = last = s;
                    }
                } else
                    free(s);
            } else
                free(s);
            node = xml_get_next_sibling(node);
        }
    }
    return 1;
}

int mss_audiocd_iswritable(void)
{
    return -1;
}

int mss_audiocd_mount(void)
{
    return 1;
}

int mss_audiocd_umount(void)
{
    return 1;
}

int mss_audiocd_getCapabilities(void *mss, uint64_t msid, uint64_t *caps)
{
    *caps |= 1;
    return 1;
}

int mss_audiocd_probe(void *mss, struct mss_probe_info *info, int **res)
{
    struct audiocd_trackinfo ti;
    int t;

    t = info->slottype;
    if ((t != 2 && t != 5 && t != 6 && t != 7 && t != 0) || audiocd_trackinfo_get(info->mountpath, &ti, 0) == -1 || (ti.flags & 1))
        return 0;
    **res = 1;
    return 50;
}

int mss_audiocd_syncfiles(struct mss *ms)
{
    struct sql_arg args[1];
    void *res;

    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &ms->msid;
    if (sql_exec(ms->db, 0x126, "SELECT DISTINCT(accurate)  FROM library WHERE msid=?1;", args, 1, &res) == -1)
        return 6;
    if (qdb_rows(res) == 1 && *(uint64_t *)qdb_cell(res, 0, 0) == 1) {
        qdb_freeresult(res);
        if (verbose > 2)
            MME_LOG(5, "mss_audiocd_syncfiles", 219, 3, "CD media store %llu has no inaccurate entries; not syncing.", ms->msid);
        return 0;
    }
    qdb_freeresult(res);
    return sync_ms_metadata(ms, 0);
}

int mss_audiocd_sync(struct mss *ms, int stage)
{
    int rc;

    if (stage == 1 || stage == 2)
        return 0;
    rc = mss_audiocd_syncfiles(ms);
    if (rc != 0)
        return rc;
    if (mmpl_folders_set_synced(ms->db, ms->msid, 1, 1, ms->target->folderid) == -1)
        return 6;
    return 0;
}

int mss_audiocd_getid(void *mss, const char *path, char *buf, unsigned size)
{
    char *p;
    int fd;
    int n;

    if (size <= 8) {
        MME_LOG(2, "mss_audiocd_getid", 293, 0, "Space for ID string too small (%u); need minimum %u bytes.", size, 9);
        return -1;
    }
    p = alloca(strlen(path) + 14);
    if (p == NULL) {
        MME_LOG(2, "mss_audiocd_getid", 299, 0, "Could not allocate memory!");
        return -1;
    }
    buf[0] = '\0';
    buf[8] = '\0';
    sprintf(p, "%s/.info./cddb", path);
    fd = open64(p, O_RDONLY);
    if (fd == -1)
        return -1;
    n = read(fd, buf, 8);
    close(fd);
    if (n != 8) {
        if (verbose > 0)
            MME_LOG(5, "mss_audiocd_getid", 313, 1, "DISC-ID shorter than 8 bytes");
        return -1;
    }
    return 1;
}

const char *audiocd_graph_get(int type, int slottype)
{
    struct audiocd_slot *s;
    const char *g;

    g = NULL;
    s = audiocd_slots;
    if (type != 1 || s == NULL || slottype == 0)
        return NULL;
    for (; s != NULL; s = s->next) {
        if (s->slottype == slottype) {
            g = s->graph;
            break;
        }
    }
    return g;
}

const char *mss_audiocd_getgraphtype(void *mss, struct mss_graph_info *info)
{
    return audiocd_graph_get(info->type, info->slottype);
}

int mss_audiocd_unused(void)
{
    return 1;
}
