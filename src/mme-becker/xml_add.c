#include "xml.h"

void xml_child_add(struct xml_node *parent, struct xml_node *node)
{
    struct xml_node **pp;
    struct xml_node *n;

    node->doc = parent->doc;
    pp = &parent->children;
    for (n = parent->children; n; n = n->next)
        pp = &n->next;
    node->prevp = pp;
    *pp = node;
    do {
        node->parent = parent;
        node = node->next;
    } while (node);
}

struct xml_node *xml_add_entry(struct xml_node *parent, const char *name, int len)
{
    struct xml_node *node;

    if (name && !xmlnameok(name, len))
        return NULL;
    node = xml_node_new(2);
    if (node) {
        if (name && xml_buf_append(&node->u.elem.name, name, len) == -1) {
            xml_node_delete(node);
            return NULL;
        }
        xml_child_add(parent, node);
    }
    return node;
}

int xml_add_attr(struct xml_node *elem, const char *name, const char *value)
{
    struct xml_node *node;
    struct xml_node **pp;
    struct xml_node *n;

    if (name && !xmlnameok(name, 0))
        return -1;
    if (name && !value)
        return -1;
    node = xml_node_new(3);
    if (node) {
        if (name) {
            int rc;

            rc = xml_buf_append(&node->u.attr.name, name, 0);
            if (rc == -1) {
                xml_node_delete(node);
                return rc;
            }
            if (value) {
                int rc;

                rc = xml_buf_append(&node->u.attr.value, value, 0);
                if (rc == -1) {
                    xml_node_delete(node);
                    return rc;
                }
            }
        }
        node->doc = elem->doc;
        pp = &elem->u.elem.attrs;
        for (n = elem->u.elem.attrs; n; n = n->next)
            pp = &n->next;
        node->prevp = pp;
        *pp = node;
    }
    return 0;
}

int xml_add_chars(struct xml_node *node, const char *s, int len)
{
    struct xml_node **pp;
    struct xml_node *last;
    struct xml_node *text;
    int rc;

    pp = &node->children;
    for (last = NULL; *pp; pp = &last->next)
        last = *pp;
    if (last && last->type == 4)
        return xml_buf_append(&last->u.text.chars, s, len);
    text = xml_node_new(4);
    if (text) {
        rc = xml_buf_append(&text->u.text.chars, s, len);
        if (rc == -1) {
            xml_node_delete(text);
            return rc;
        }
        xml_child_add(node, text);
        return 0;
    }
    return -1;
}

struct xml_node *xml_add_data(struct xml_node *parent, const char *name, const char *s, int len)
{
    struct xml_node *node;

    node = xml_add_entry(parent, name, 0);
    if (node && s && xml_add_chars(node, s, len) == -1) {
        xml_node_delete(node);
        node = NULL;
    }
    return node;
}

struct xml_node *xml_loadent(struct xml_node *cur, struct xml_buf *buf)
{
    struct xml_node *node;
    int n;

    if (cur == NULL) {
        MME_LOG(2, "loadent", 921, 0, "cur is NULL, parse error");
        return NULL;
    }
    if (buf->data[1] == '/')
        return cur ? cur->parent : NULL;
    for (n = 1; xmlnameok(buf->data + 1, n); n++)
        ;
    n--;
    node = xml_add_entry(cur, buf->data + 1, n);
    if (buf->data[buf->len - 2] == '/')
        return cur;
    return node;
}

int xml_loadchars(struct xml_node *node, struct xml_buf *buf)
{
    struct xml_buf *b;
    int n;

    if (xml_tmpbuf == NULL) {
        xml_tmpbuf = xml_buf_new(buf->len + 100);
        if (xml_tmpbuf == NULL)
            return -1;
    }
    if (buf->len > xml_tmpbuf->size - 1)
        xml_buf_grow(xml_tmpbuf, buf->len + 200);
    xml_tmpbuf->len = 0;
    for (;;) {
        n = xmldecode(buf->data, buf->len, xml_tmpbuf->data, xml_tmpbuf->size - 1);
        if (n == -1)
            return -1;
        if (n < xml_tmpbuf->size - 1)
            break;
        if (xml_buf_grow(xml_tmpbuf, n + 200) == -1)
            return -1;
    }
    xml_tmpbuf->data[n] = 0;
    b = xml_tmpbuf;
    b->len = n;
    return xml_add_chars(node, b->data, n);
}
