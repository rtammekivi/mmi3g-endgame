#include <dirent.h>
#include <unistd.h>
#include "mmeint.h"

struct nosync_path {
    struct nosync_path *next;
    int pad4;
    uint64_t storagetype;
    int len;
    int prefix;
    char path[4];
};

struct mss_probe_info {
    const char *mountpath;
    int slottype;
};

extern struct nosync_path *nosync_paths __asm__("d_0822dde0");
extern int maxrootentries;

void *xml_get_child(void *node);
void *xml_get_next_sibling(void *node);
int xml_get_node_attr_value_uint64(void *node, const char *name, uint64_t *value);
int xml_get_node_value_string(void *node, const char *name, char *buf, int *len);
int xml_get_node_value_int(void *node, const char *name, int *value);
const char *ixmlNode_getNodeName(void *node);
int fs_dev_id_get(const char *path, char *buf, unsigned size);
int fs_volume_get(const char *path, char *buf, unsigned size, int flags);

int mss_nosync_init(void)
{
    uint64_t type;
    int len;
    void *node;
    const char *name;
    struct nosync_path *p;
    char *s;

    MME_VLOG(1, 5, "mss_nosync_init", 58, 2, "Initializing MSS 'nosync'.");
    node = conf_get_element("Database/Synchronization/MSS/nosync");
    if (node == NULL) {
        MME_VLOG(0, 3, "mss_nosync_init", 66, 1, "No configuration element found for MSS 'nosync'.");
        return -1;
    }
    node = xml_get_child(node);
    while (node != NULL) {
        name = ixmlNode_getNodeName(node);
        if (name == NULL || strcmp(name, "path") != 0) {
            if (name != NULL && strcmp(name, "maxrootentries") == 0) {
                xml_get_node_value_int(node, NULL, &maxrootentries);
                node = xml_get_next_sibling(node);
                continue;
            }
            MME_VLOG(0, 3, "mss_nosync_init", 84, 1, "Invalid configuration element found for MSS 'nosync': %s", name ? name : "NULL");
            node = xml_get_next_sibling(node);
            continue;
        }
        if (xml_get_node_attr_value_uint64(node, "storagetype", &type) != 0) {
            MME_VLOG(0, 3, "mss_nosync_init", 99, 1, "Invalid configuration element found for MSS 'nosync'.");
            node = xml_get_next_sibling(node);
            continue;
        }
        if (type > 10000) {
            MME_VLOG(0, 3, "mss_nosync_init", 106, 1, "Storagetype too large: %llu, max is %u", type, 10000);
            node = xml_get_next_sibling(node);
            continue;
        }
        len = 0;
        if (xml_get_node_value_string(node, NULL, NULL, &len) != 0 || len > 3999) {
            MME_VLOG(0, 3, "mss_nosync_init", 115, 1, "Invalid configuration element found for MSS 'nosync'.");
            node = xml_get_next_sibling(node);
            continue;
        }
        len++;
        p = calloc(1, len + 24);
        if (p == NULL) {
            MME_VLOG(0, 3, "mss_nosync_init", 127, 1, "Invalid configuration element found for MSS 'nosync'.");
            node = xml_get_next_sibling(node);
            continue;
        }
        p->storagetype = type;
        p->len = len;
        if (xml_get_node_value_string(node, NULL, p->path, &len) != 0) {
            free(p);
            MME_VLOG(0, 3, "mss_nosync_init", 138, 1, "Invalid configuration element found for MSS 'nosync'.");
            node = xml_get_next_sibling(node);
            continue;
        }
        s = strchr(p->path, '/');
        p->prefix = s != NULL ? s - p->path : p->len;
        p->next = nosync_paths;
        nosync_paths = p;
        node = xml_get_next_sibling(node);
    }
    return 1;
}

int mss_nosync_getCapabilities(void)
{
    return 1;
}

int mss_nosync_probe(void *mss, struct mss_probe_info *info, int **res)
{
    char path[4000];
    int count;
    DIR *dir;
    struct dirent64 *d;
    struct nosync_path *p;
    int len;
    char c;

    if (nosync_paths == NULL)
        return 0;
    len = strlen(info->mountpath);
    if (len > 3997)
        return -1;
    strncpy(path, info->mountpath, sizeof(path));
    path[len] = '/';
    len++;
    dir = opendir(info->mountpath);
    if (dir == NULL) {
        MME_LOG(2, "mss_nosync_probe", 208, 0, "Unable to opendir mountpath %s: %s", info->mountpath, strerror(errno));
        return -1;
    }
    count = 0;
    while (count++ < maxrootentries && (d = readdir64(dir)) != NULL) {
        for (p = nosync_paths; p != NULL; p = p->next) {
            if (strncmp(p->path, d->d_name, p->prefix) != 0)
                continue;
            if (p->prefix == p->len) {
                closedir(dir);
                **res = p->storagetype;
                return 90;
            }
            c = d->d_name[p->prefix];
            if (c != '\0')
                continue;
            strncpy(path + len, p->path, sizeof(path) - len);
            path[sizeof(path) - 1] = c;
            if (eaccess(path, R_OK) == 0) {
                closedir(dir);
                **res = p->storagetype;
                return 90;
            }
        }
    }
    closedir(dir);
    return 0;
}

int mss_nosync_sync(void)
{
    return 0;
}

int mss_nosync_getid(void *mss, const char *path, char *buf, unsigned size)
{
    return fs_dev_id_get(path, buf, size);
}

int mss_nosync_getname(struct sync_ctx *c, char *buf)
{
    if (fs_volume_get(c->mountpath, buf, 128, 1) >= 0)
        return 1;
    return -1;
}
