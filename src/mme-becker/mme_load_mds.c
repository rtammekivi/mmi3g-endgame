#include <dlfcn.h>
#include "mmeint.h"

struct mds {
    const char *name;
    int version;
};

extern struct mds *mdstable_internal[];
extern struct mds **mdstable;

void *xml_get_child(void *node);
void *xml_get_next_sibling(void *node);
const char *ixmlNode_getNodeName(void *node);
int xml_get_node_attr_value_string(void *node, const char *attr, char *buf, int *len);

int mme_load_mds(void)
{
    char name[4000];
    int len;
    unsigned size = 0;
    int i;
    void *node;
    const char *nm;
    void *h;
    struct mds *mds;
    struct mds **p;

    for (i = 0; mdstable_internal[i] != NULL; size += sizeof *mdstable, i++)
        ;
    size += sizeof *mdstable;
    if ((mdstable = malloc(size)) == NULL) {
        MME_LOG(1, "mme_load_mds", 83, 0, "Could not allocate mdstable: %s!", strerror(errno));
        return -1;
    }
    memcpy(mdstable, mdstable_internal, size);
    node = conf_get_element("Database/Synchronization/MDS");
    if (node == NULL) {
        MME_VLOG(0, 3, "mme_load_mds", 91, 1, "No dynamic MDS libraries configured");
        return 0;
    }
    node = xml_get_child(node);
    while (node != NULL) {
        nm = ixmlNode_getNodeName(node);
        if (nm == NULL || strcmp(nm, "dll") != 0) {
            node = xml_get_next_sibling(node);
            continue;
        }
        len = sizeof name;
        if (xml_get_node_attr_value_string(node, "name", name, &len) != 0) {
            MME_LOG(1, "mme_load_mds", 116, 0, "Couldn't get dll name %s", strerror(errno));
        } else if ((h = dlopen(name, RTLD_NOW)) != NULL) {
            if ((mds = dlsym(h, "mme_mds")) != NULL) {
                if (mds->version != 1) {
                    MME_LOG(1, "mme_load_mds", 128, 0, "Version mismatch with MDS %s, got %x expected %x!", name, mds->version, 1);
                    node = xml_get_next_sibling(node);
                    continue;
                } else {
                    if ((p = realloc(mdstable, size + sizeof *mdstable)) == NULL) {
                        MME_LOG(1, "mme_load_mds", 138, 0, "Could not grow mdstable: %s!", strerror(errno));
                        return 0;
                    }
                    mdstable = p;
                    size += sizeof *mdstable;
                    mdstable[size / sizeof *mdstable - 2] = mds;
                    mdstable[size / sizeof *mdstable - 1] = NULL;
                    node = xml_get_next_sibling(node);
                    continue;
                }
            } else {
                MME_LOG(1, "mme_load_mds", 150, 0, "Couldn't find \"mme_mds\" symbol in %s DLL", name);
                node = xml_get_next_sibling(node);
                continue;
            }
        } else {
            MME_LOG(1, "mme_load_mds", 155, 0, "Couldn't load %s DLL (%s)", name, strerror(errno));
        }
        node = xml_get_next_sibling(node);
    }
    return 0;
}
