#include "xml.h"

struct xml_node *xmlsection(struct xml_node *node, const char *path, int create)
{
    struct xml_node *n;
    struct xml_node *res;
    const char *end;
    int len;

    end = strchr(path, '/');
    if (end) {
        len = end - path;
    } else {
        len = strlen(path);
        end = path + len;
    }
    for (n = node->children; n; n = n->next) {
        struct xml_buf *name;

        n->type = 2;
        name = &n->u.elem.name;
        if (name->len == len && strncmp(path, name->data, len) == 0)
            break;
    }
    if (n == NULL) {
        struct xml_node *t;

        if (!create)
            return NULL;
        t = xml_add_entry(node, path, len);
        if (t == NULL)
            return NULL;
        n = t;
    }
    res = n;
    if (*end == 0)
        return res;
    return xmlsection(res, end + 1, create);
}

struct xml_node *xmldocsection(struct xml_node *doc, const char *path)
{
    return xmlsection(doc, path, 1);
}

struct xml_node *xmladdsection(struct xml_node *node, const char *name)
{
    struct xml_node *n;

    n = xml_add_entry(node, name, 0);
    if (n == NULL)
        return NULL;
    return n;
}

struct xml_node *xmlgetdocsection(struct xml_node *doc, const char *path)
{
    return xmlsection(doc, path, 0);
}

int xmlgetsections(struct xml_node *node, const char *path, struct xml_node **list, int max)
{
    struct xml_node *first;
    struct xml_node *n;
    int count = 0;

    first = xmlsection(node, path, 0);
    if (first) {
        if (count < max)
            list[count] = first;
        count++;
        if (first->type == 2) {
            for (n = first->next; n; n = n->next) {
                if (n->type == 2 && first->u.elem.name.len == n->u.elem.name.len &&
                    strcmp(first->u.elem.name.data, n->u.elem.name.data) == 0) {
                    if (count < max)
                        list[count] = n;
                    count++;
                }
            }
        }
    }
    return count;
}

int xmlgetdocsections(struct xml_node *doc, const char *path, struct xml_node **list, int max)
{
    return xmlgetsections(doc, path, list, max);
}

struct xml_node **xmlgetsectionlist(struct xml_node *doc, const char *path, const char *name)
{
    struct xml_node *sec;
    struct xml_node **list;
    int n;

    if (doc->u.doc.list == NULL) {
        doc->u.doc.size = 10;
        doc->u.doc.list = malloc(10 * sizeof *list);
        if (doc->u.doc.list == NULL)
            return NULL;
        doc->u.doc.list[0] = NULL;
    }
    sec = xmlgetdocsection(doc, path);
    if (sec) {
        for (;;) {
            n = xmlgetsections(sec, name, doc->u.doc.list, doc->u.doc.size);
            if (n == -1)
                return NULL;
            if (n + 1 >= doc->u.doc.size) {
                n += 5;
                list = realloc(doc->u.doc.list, n * sizeof *list);
                if (list) {
                    doc->u.doc.list = list;
                    doc->u.doc.size = n;
                }
            } else {
                break;
            }
        }
        doc->u.doc.list[n] = NULL;
    }
    return doc->u.doc.list;
}

char *xmlgetdata(struct xml_node *node)
{
    struct xml_node *n;

    if (node->type == 2) {
        for (n = node->children; n; n = n->next) {
            if (n->type == 4)
                return n->u.text.chars.data;
        }
    }
    return NULL;
}

char *xmlgetfield(struct xml_node *node, const char *path)
{
    const char *end;
    int len;

    end = strchr(path, '/');
    if (end) {
        len = end - path;
    } else {
        len = strlen(path);
        end = path + len;
    }
    for (node = node->children; node; node = node->next) {
        struct xml_buf *name;

        node->type = 2;
        name = &node->u.elem.name;
        if (name->len == len && strncmp(path, name->data, len) == 0)
            break;
    }
    if (node == NULL)
        return NULL;
    if (*end)
        return xmlgetfield(node, end + 1);
    return xmlgetdata(node);
}

char *xmlgetdocfield(struct xml_node *doc, const char *path)
{
    return xmlgetfield(doc, path);
}

int xmlupdatefield(struct xml_node *node, const char *path, const char *value)
{
    struct xml_node *sec;
    struct xml_node *n;

    if (node->type != 2)
        return -1;
    sec = xmlsection(node, path, value != NULL);
    if (sec == NULL)
        return value ? -1 : 0;
    for (n = sec->children; n && n->type != 4; n = n->next)
        ;
    if (value) {
        if (n) {
            if (*value)
                xml_buf_set(&n->u.text.chars, value, 0);
            else
                xml_node_delete(n);
        } else if (*value) {
            xml_add_chars(sec, value, 0);
        }
    } else {
        if (n)
            xml_node_delete(n);
        if (sec->children == NULL)
            xml_node_delete(sec);
    }
    return 0;
}
