#include <alloca.h>
#include <limits.h>
#include "mmeint.h"

struct ixml_node {
    char *nodeName;
    char *nodeValue;
    int nodeType;
    char *namespaceURI;
    char *prefix;
    char *localName;
    int readOnly;
    struct ixml_node *parentNode;
    struct ixml_node *firstChild;
    struct ixml_node *prevSibling;
    struct ixml_node *nextSibling;
    struct ixml_node *firstAttr;
    void *ownerDocument;
};

int ixmlLoadDocumentEx(const char *path, void **doc);
const char *ixmlResultString(int rc);
void ixmlDocument_free(void *doc);
const char *ixmlNode_getNodeName(struct ixml_node *node);
const char *ixmlNode_getNodeValue(struct ixml_node *node);
int ixmlNode_getNodeType(struct ixml_node *node);

struct ixml_node *xml_find_node(struct ixml_node *node, const char *path);
struct ixml_node *xml_find_child_by_name(struct ixml_node *node, const char *name);
struct ixml_node *xml_find_sibling_by_name(struct ixml_node *node, const char *name);
int xml_get_node_value_string(struct ixml_node *node, const char *name, char *buf, int *len);
int xml_get_node_attr_value_string(struct ixml_node *node, const char *name, char *buf, int *len);

void *xml_open_document(const char *path)
{
    void *doc = NULL;
    int rc;

    rc = ixmlLoadDocumentEx(path, &doc);
    if (rc)
        MME_LOG(2, "xml_open_document", 29, 0, "Unable to load document from \"%s\": %s.", path, ixmlResultString(rc));
    return doc;
}

void xml_close_document(void *doc)
{
    if (doc)
        ixmlDocument_free(doc);
}

struct ixml_node *xml_find_node_by_attribute(struct ixml_node *node, const char *path, const char *name,
                                             const char *attr, const char *value)
{
    struct ixml_node *found = NULL;
    struct ixml_node *n;

    node = xml_find_node(node, path);
    if (node && attr && value) {
        for (n = xml_find_sibling_by_name(node->firstChild, name); n; n = xml_find_sibling_by_name(n->nextSibling, name)) {
            struct ixml_node *a;

            a = xml_find_sibling_by_name(n->firstAttr, attr);
            if (a && stricmp(ixmlNode_getNodeValue(a), value) == 0) {
                found = n;
                break;
            }
        }
    }
    return found;
}

struct ixml_node *xml_find_child_by_name(struct ixml_node *node, const char *name)
{
    struct ixml_node *found = NULL;

    if (node && name)
        found = xml_find_sibling_by_name(node->firstChild, name);
    return found;
}

struct ixml_node *xml_find_sibling_by_name(struct ixml_node *node, const char *name)
{
    struct ixml_node *n = NULL;

    if (name) {
        for (n = node; n; n = n->nextSibling) {
            const char *s;

            s = ixmlNode_getNodeName(n);
            if (stricmp(name, s) == 0)
                break;
        }
    }
    return n;
}

struct ixml_node *xml_find_node(struct ixml_node *node, const char *path)
{
    struct ixml_node *found = NULL;
    char *buf;
    char *p;
    char *sep;

    if (node && path) {
        if (*path == 0)
            return node;
        buf = alloca(strlen(path) + 1);
        p = buf;
        if (p) {
            strcpy(buf, path);
            for (found = node; found; p = sep + 1) {
                sep = strchr(p, '/');
                if (sep)
                    *sep = 0;
                found = xml_find_child_by_name(found, p);
                if (sep == NULL)
                    break;
            }
        }
    }
    return found;
}

struct ixml_node *xml_get_child(struct ixml_node *node)
{
    struct ixml_node *n = NULL;

    if (node)
        n = node->firstChild;
    return n;
}

struct ixml_node *xml_get_next_sibling(struct ixml_node *node)
{
    struct ixml_node *n = NULL;

    if (node)
        n = node->nextSibling;
    return n;
}

struct ixml_node *xml_get_attr(struct ixml_node *node)
{
    struct ixml_node *n = NULL;

    if (node)
        n = node->firstAttr;
    return n;
}

struct ixml_node *xml_get_next_attr(struct ixml_node *attr)
{
    return attr;
}

int xml_get_node_value_int(struct ixml_node *node, const char *name, int *value)
{
    char buf[64];
    int len;
    int rc = -1;

    len = sizeof buf;
    if (value && xml_get_node_value_string(node, name, buf, &len) == 0 && sscanf(buf, "%d", value) == 1)
        rc = 0;
    return rc;
}

int xml_get_node_value_uint64(struct ixml_node *node, const char *name, uint64_t *value)
{
    char buf[64];
    int len;
    int rc = -1;

    len = sizeof buf;
    if (value && xml_get_node_value_string(node, name, buf, &len) == 0 && sscanf(buf, "%llu", value) == 1)
        rc = 0;
    return rc;
}

int xml_get_node_value_string(struct ixml_node *node, const char *name, char *buf, int *len)
{
    const char *value;
    int rc = -1;

    if (len == NULL || node == NULL)
        return -1;
    if (name) {
        node = xml_find_child_by_name(node, name);
        if (node == NULL)
            return -1;
    }
    if (buf && *len > 0)
        *buf = 0;
    if (node->firstChild && ixmlNode_getNodeType(node->firstChild) == 3) {
        value = ixmlNode_getNodeValue(node->firstChild);
        if (value) {
            if (*len > 0 && buf) {
                strncpy(buf, value, *len);
                buf[*len - 1] = 0;
            }
            *len = strlen(value);
            rc = 0;
        }
    }
    return rc;
}

const char *xml_get_node_value(struct ixml_node *node)
{
    return ixmlNode_getNodeValue(node);
}

int xml_get_node_attr_value_uint64(struct ixml_node *node, const char *name, uint64_t *value)
{
    char buf[64];
    int len;
    int rc = -1;

    len = sizeof buf;
    if (value && xml_get_node_attr_value_string(node, name, buf, &len) == 0 && sscanf(buf, "%llu", value) == 1)
        rc = 0;
    return rc;
}

int xml_get_node_attr_value_int(struct ixml_node *node, const char *name, int *value)
{
    char buf[64];
    int len;
    char *end;
    long v;
    int rc;

    len = sizeof buf;
    if (value == NULL) {
        errno = EINVAL;
        return -1;
    }
    rc = xml_get_node_attr_value_string(node, name, buf, &len);
    if (rc == 0) {
        errno = 0;
        v = strtol(buf, &end, 0);
        if (buf[0] && *end == 0) {
            if (!((v == LONG_MAX || v == LONG_MIN) && errno == ERANGE)) {
                if (v >= INT_MIN && v <= INT_MAX) {
                    *value = v;
                    return 0;
                }
            }
        }
    }
    return -1;
}

int xml_get_node_attr_value_string(struct ixml_node *node, const char *name, char *buf, int *len)
{
    struct ixml_node *a;
    int rc = -1;

    if (name == NULL || len == NULL || node == NULL)
        return -1;
    if (buf && *len > 0)
        *buf = 0;
    for (a = node->firstAttr; a; a = a->nextSibling) {
        const char *s;

        s = ixmlNode_getNodeName(a);
        if (ixmlNode_getNodeType(a) == 2 && strcmp(name, s) == 0 && (s = ixmlNode_getNodeValue(a)) != NULL) {
            if (*len > 0 && buf) {
                strncpy(buf, s, *len);
                buf[*len - 1] = 0;
            }
            *len = strlen(s);
            rc = 0;
            break;
        }
    }
    return rc;
}

const char *xml_get_node_name(struct ixml_node *node)
{
    return ixmlNode_getNodeName(node);
}
