#include "mmeint.h"

void *xml_get_child(void *node);
void *xml_get_next_sibling(void *node);
int xml_get_node_attr_value_uint64(void *node, const char *name, uint64_t *value);
const char *ixmlNode_getNodeName(void *node);

extern unsigned short purgeable_types[128] __asm__("d_08233518");
extern unsigned purgeable_count __asm__("d_0822bc2c");

int storage_type_add_purgeable(unsigned short type) __asm__("FUN_08199bc0");

int storage_type_add_purgeable(unsigned short type)
{
    unsigned i;

    for (i = 0; i < 128; i++) {
        if (purgeable_types[i] == 0) {
            purgeable_types[i] = type;
            purgeable_count++;
            return 0;
        }
    }
    MME_LOG(2, "storage_type_add_purgeable", 58, 0, "Too many purgeable media store storage types used.");
    return -1;
}

int purgeable_init(void *node)
{
    uint64_t type;
    const char *name;

    memset(purgeable_types, 0, sizeof purgeable_types);
    purgeable_count = 0;
    if (verbose > 1)
        MME_LOG(5, "purgeable_init", 75, 2, "Collecting list of purgeable storage types.");
    for (node = xml_get_child(node); node != NULL; node = xml_get_next_sibling(node)) {
        while ((name = ixmlNode_getNodeName(node)) != NULL && strcmp(name, "MediastoreMatching") == 0
               && xml_get_node_attr_value_uint64(node, "storagetype", &type) == 0) {
            if (type > 10000) {
                MME_VLOG(0, 3, "purgeable_init", 100, 1, "Storagetype too large: %llu, max is %u.", type, 10000);
            } else {
                if (storage_type_add_purgeable(type) == -1)
                    return -1;
                MME_VLOG(1, 5, "purgeable_init", 112, 2, "Storage type %llu configured as purgeable.", type);
            }
            break;
        }
    }
    return 0;
}

char storage_type_purgeable(unsigned short type)
{
    unsigned i;

    for (i = 0; i < purgeable_count; i++)
        if (purgeable_types[i] == type)
            return 1;
    return 0;
}
