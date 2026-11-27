#include <unistd.h>
#include "mmeint.h"

struct conf_strval {
    int val;
    const char *name;
};

void *xml_open_document(const char *fname);
void xml_close_document(void *doc);
void *xml_find_node(void *node, const char *path);
void *xml_get_child(void *node);
void *xml_get_next_sibling(void *node);
int xml_get_node_value_int(void *node, const char *name, int *value);
int xml_get_node_value_uint64(void *node, const char *name, uint64_t *value);
int xml_get_node_value_string(void *node, const char *name, char *buf, int *len);
int xml_get_node_attr_value_int(void *node, const char *attr, int *value);
int xml_get_node_attr_value_string(void *node, const char *attr, char *buf, unsigned *len);
void *ixmlNode_getAttributes(void *node);
void *ixmlNamedNodeMap_getNamedItem(void *map, const char *name);
const char *ixmlNode_getNodeValue(void *node);
const char *ixmlNode_getNodeName(void *node);
int sync_setup_skip_file(const char *pattern);
int browse_setup_skip_file(const char *pattern);
int purgeable_init(void *node);
int mme_util_init_extensions(void);
int conf_get_attr_str(const char *path, const char *attr, char *buf, int size);
int conf_get_bool_from_attr(const char *path, const char *attr, char *out, char def);
int conf_get_int32_from_element(void *el, const char *path, int *out, int def);
int conf_get_int32(const char *path, int *out, int def);
int conf_get_int32_from_strings_from_element(void *el, const char *path, int *out, struct conf_strval *tab, int def);
int conf_get_int32_from_strings(const char *path, int *out, struct conf_strval *tab, int def);
int conf_get_uint64_from_element(void *el, const char *path, uint64_t *out, uint64_t def);
int conf_get_uint64(const char *path, uint64_t *out, uint64_t def);
int conf_get_str_from_element(void *el, const char *path, char *buf, int size, const char *def);
int conf_get_str_len_from_element(void *el, const char *path);
int conf_get_str(const char *path, char *buf, int size, const char *def);
int conf_get_str_from_element_attr(void *el, const char *path, const char *attr, char *buf, int size, const char *def);

extern void *conf_doc;
extern void *conf_root;
extern struct conf_strval conf_bool_strings[];
extern const char conf_str_true[];
extern const char conf_str_false[];

void conf_deinit(void)
{
    xml_close_document(conf_doc);
    conf_doc = NULL;
    conf_root = NULL;
}

void *conf_get_element(const char *path)
{
    return xml_find_node(conf_root, path);
}

int conf_get_attr_str(const char *path, const char *attr, char *buf, int size)
{
    void *node;
    const char *val;

    if (path == NULL || attr == NULL) {
        errno = EINVAL;
        return -1;
    }
    if ((node = xml_find_node(conf_root, path)) == NULL)
        return -1;
    if ((node = ixmlNode_getAttributes(node)) == NULL)
        return -1;
    if ((node = ixmlNamedNodeMap_getNamedItem(node, attr)) == NULL)
        return -1;
    if ((val = ixmlNode_getNodeValue(node)) == NULL)
        return -1;
    if (buf != NULL && size != 0) {
        strncpy(buf, val, size - 1);
        buf[size - 1] = 0;
    }
    return 0;
}

int conf_get_bool_from_attr(const char *path, const char *attr, char *out, char def)
{
    char buf[128];
    int i;

    if (out == NULL)
        return -1;
    if (conf_get_attr_str(path, attr, buf, sizeof buf) == 0) {
        for (i = 0; conf_bool_strings[i].name != NULL; i++) {
            if (strcmp(conf_bool_strings[i].name, buf) == 0) {
                *out = conf_bool_strings[i].val != 0;
                MME_VLOG(1, 5, "conf_get_bool_from_attr", 957, 2, "\"%s\" attribute \"%s\" set %s (%s).", path, attr, *out ? conf_str_true : conf_str_false, buf);
                return 0;
            }
        }
    }
    MME_VLOG(1, 3, "conf_get_bool_from_attr", 968, 2, "\"%s\" attribute \"%s\" set %s (default).", path, attr, def ? conf_str_true : conf_str_false);
    *out = def;
    return 0;
}

int conf_get_int32_from_element(void *el, const char *path, int *out, int def)
{
    if (out == NULL)
        return -1;
    if (xml_get_node_value_int(xml_find_node(el, path), NULL, out) == 0) {
        MME_VLOG(1, 5, "conf_get_int32_from_element", 987, 2, "\"%s\" set to %d.", path, *out);
    } else {
        MME_VLOG(1, 3, "conf_get_int32_from_element", 990, 2, "\"%s\" set to %d (default).", path, def);
        *out = def;
    }
    return 0;
}

int conf_get_int32(const char *path, int *out, int def)
{
    return conf_get_int32_from_element(conf_root, path, out, def);
}

int conf_get_int32_from_strings_from_element(void *el, const char *path, int *out, struct conf_strval *tab, int def)
{
    char buf[128];
    int len = sizeof buf;
    int i;

    if (path == NULL || out == NULL || tab == NULL)
        return -1;
    if (xml_get_node_value_string(xml_find_node(el, path), NULL, buf, &len) == 0) {
        for (i = 0; tab[i].name != NULL; i++) {
            if (strcmp(tab[i].name, buf) == 0) {
                *out = tab[i].val;
                MME_VLOG(1, 5, "conf_get_int32_from_strings_from_element", 1028, 2, "\"%s\" set to %d (%s).", path, *out, buf);
                return 0;
            }
        }
    }
    MME_VLOG(1, 3, "conf_get_int32_from_strings_from_element", 1038, 2, "\"%s\" set to %d (default).", path, def);
    *out = def;
    return 0;
}

int conf_get_int32_from_strings(const char *path, int *out, struct conf_strval *tab, int def)
{
    return conf_get_int32_from_strings_from_element(conf_root, path, out, tab, def);
}

int conf_get_bool_from_element(void *el, const char *path, char *out, char def)
{
    char buf[128];
    int len = sizeof buf;
    int i;

    if (path == NULL || out == NULL)
        return -1;
    if (xml_get_node_value_string(xml_find_node(el, path), NULL, buf, &len) == 0) {
        for (i = 0; conf_bool_strings[i].name != NULL; i++) {
            if (strcmp(conf_bool_strings[i].name, buf) == 0) {
                *out = conf_bool_strings[i].val != 0;
                MME_VLOG(1, 5, "conf_get_bool_from_element", 1076, 2, "\"%s\" set %s (%s).", path, *out ? conf_str_true : conf_str_false, buf);
                return 0;
            }
        }
    }
    MME_VLOG(1, 3, "conf_get_bool_from_element", 1086, 2, "\"%s\" set %s (default).", path, def ? conf_str_true : conf_str_false);
    *out = def;
    return 0;
}

int conf_get_bool(const char *path, char *out, char def)
{
    return conf_get_bool_from_element(conf_root, path, out, def);
}

int conf_get_uint64_from_element(void *el, const char *path, uint64_t *out, uint64_t def)
{
    if (out == NULL) {
        errno = EINVAL;
        return -1;
    }
    if (xml_get_node_value_uint64(xml_find_node(el, path), NULL, out) == 0) {
        MME_VLOG(1, 5, "conf_get_uint64_from_element", 1111, 2, "\"%s\" set to %llu.", path, *out);
    } else {
        MME_VLOG(1, 3, "conf_get_uint64_from_element", 1114, 2, "\"%s\" set to %llu (default).", path, def);
        *out = def;
    }
    return 0;
}

int conf_get_uint64(const char *path, uint64_t *out, uint64_t def)
{
    return conf_get_uint64_from_element(conf_root, path, out, def);
}

int conf_get_str_from_element(void *el, const char *path, char *buf, int size, const char *def)
{
    void *node;
    int rc = 0;

    node = xml_find_node(el, path);
    if (buf != NULL && size != 0) {
        if (xml_get_node_value_string(node, NULL, buf, &size) == 0) {
            MME_VLOG(1, 5, "conf_get_str_from_element", 1138, 2, "\"%s\" set to \"%s\".", path, buf);
        } else if (def != NULL) {
            MME_VLOG(1, 3, "conf_get_str_from_element", 1141, 2, "\"%s\" set to \"%s\" (default).", path, def);
            strncpy(buf, def, size - 1);
            buf[size - 1] = 0;
        } else {
            MME_VLOG(0, 3, "conf_get_str_from_element", 1145, 1, "\"%s\" has no configuration and no default.", path);
            rc = -1;
        }
    }
    return rc;
}

int conf_get_str_len_from_element(void *el, const char *path)
{
    void *node;
    int len = 0;
    int rc;

    node = xml_find_node(el, path);
    if (node == NULL)
        return -1;
    rc = xml_get_node_value_string(node, NULL, NULL, &len);
    if (rc == 0)
        rc = len;
    return rc;
}

int conf_get_str(const char *path, char *buf, int size, const char *def)
{
    return conf_get_str_from_element(conf_root, path, buf, size, def);
}

int conf_get_bool_from_element_attr(void *el, const char *path, const char *attr, char *out, char def)
{
    void *node;
    const char *val;
    int i;

    if (out == NULL) {
        errno = EINVAL;
        return -1;
    }
    if ((node = xml_find_node(el, path)) != NULL
        && (node = ixmlNode_getAttributes(node)) != NULL
        && (node = ixmlNamedNodeMap_getNamedItem(node, attr)) != NULL
        && (val = ixmlNode_getNodeValue(node)) != NULL) {
        for (i = 0; conf_bool_strings[i].name != NULL; i++) {
            if (strcmp(conf_bool_strings[i].name, val) == 0) {
                *out = conf_bool_strings[i].val != 0;
                MME_VLOG(1, 5, "conf_get_bool_from_element_attr", 1214, 2, "\"%s\" attribute \"%s\" set %s (%s).", path, attr, *out ? conf_str_true : conf_str_false, val);
                return 0;
            }
        }
    }
    MME_VLOG(1, 3, "conf_get_bool_from_element_attr", 1228, 2, "\"%s\" attribute \"%s\" set %s (default).", path, attr, def ? conf_str_true : conf_str_false);
    *out = def;
    return 0;
}

int conf_get_str_from_element_attr(void *el, const char *path, const char *attr, char *buf, int size, const char *def)
{
    void *node;
    const char *val;
    int rc = -1;

    if (el == NULL) {
        errno = EINVAL;
        return rc;
    }
    if ((node = xml_find_node(el, path)) != NULL
        && (node = ixmlNode_getAttributes(node)) != NULL
        && (node = ixmlNamedNodeMap_getNamedItem(node, attr)) != NULL
        && (val = ixmlNode_getNodeValue(node)) != NULL) {
        if (size != 0 && buf != NULL) {
            strncpy(buf, val, size - 1);
            buf[size - 1] = 0;
            MME_VLOG(1, 5, "conf_get_str_from_element_attr", 1262, 2, "\"%s\" attribute \"%s\" set to \"%s\".", path, attr, buf);
        }
        return 0;
    } else if (size != 0 && buf != NULL) {
        if (def != NULL) {
            strncpy(buf, def, size - 1);
            buf[size - 1] = 0;
            MME_VLOG(1, 3, "conf_get_str_from_element_attr", 1280, 2, "\"%s\" attribute \"%s\" set to \"%s\" (default).", path, attr, buf);
            rc = 0;
        } else
            MME_VLOG(1, 3, "conf_get_str_from_element_attr", 1284, 2, "\"%s\" attribute \"%s\" not set.", path, attr);
    }
    return rc;
}

int conf_get_int_from_element_attr(void *el, const char *path, const char *attr, int *out, int def)
{
    void *node;

    node = xml_find_node(el, path);
    if (node != NULL && xml_get_node_attr_value_int(node, attr, out) == 0) {
        MME_VLOG(1, 5, "conf_get_int_from_element_attr", 1303, 2, "\"%s %s\" set to %d.", path, attr, *out);
        return 0;
    }
    *out = def;
    MME_VLOG(1, 3, "conf_get_int_from_element_attr", 1310, 2, "\"%s %s\" set to %d (default).", path, attr, def);
    return 0;
}
