#include "xml.h"

void xml_buf_free(struct xml_buf *buf)
{
    if (buf->data)
        free(buf->data);
    memset(buf, 0, sizeof *buf);
}

void xml_buf_delete(struct xml_buf *buf)
{
    xml_buf_free(buf);
    free(buf);
}

struct xml_buf *xml_buf_new(int size)
{
    struct xml_buf *buf;

    buf = malloc(sizeof *buf);
    if (buf) {
        memset(buf, 0, sizeof *buf);
        if (size) {
            buf->data = malloc(size);
            if (buf->data)
                buf->size = size;
        }
    }
    return buf;
}

int xml_buf_grow(struct xml_buf *buf, int size)
{
    char *data;

    if (size <= buf->len)
        size = buf->len + 1;
    if (size > buf->size) {
        data = realloc(buf->data, size);
        if (data == NULL)
            return -1;
        buf->data = data;
        buf->size = size;
    }
    return size;
}

int xml_buf_append(struct xml_buf *buf, const char *s, int len)
{
    int need;

    if (len == 0)
        len = strlen(s);
    need = len + buf->len + 1;
    if (need > buf->size) {
        if (xml_buf_grow(buf, need) == -1)
            return -1;
    }
    memcpy(buf->data + buf->len, s, len);
    buf->len += len;
    buf->data[buf->len] = 0;
    return 0;
}

int xml_buf_set(struct xml_buf *buf, const char *s, int len)
{
    buf->len = 0;
    return xml_buf_append(buf, s, len);
}

struct xml_buf *xml_buf_dup(struct xml_buf *buf)
{
    struct xml_buf *dup;

    dup = xml_buf_new(buf->len + 1);
    if (dup) {
        memcpy(dup->data, buf->data, buf->len + 1);
        dup->len = buf->len;
    }
    return dup;
}

struct xml_node *xml_node_new(unsigned type)
{
    struct xml_node *node;
    size_t size;

    switch (type) {
    case 0:
        size = 24;
        break;
    case 1:
        size = 44;
        break;
    case 2:
        size = 40;
        break;
    case 3:
        size = 48;
        break;
    case 4:
        size = 36;
        break;
    default:
        return NULL;
    }
    node = malloc(size);
    if (node) {
        memset(node, 0, size);
        node->prevp = &node->next;
        node->type = type;
    }
    return node;
}

void xml_unlink(struct xml_node *node)
{
    if ((*node->prevp = node->next) != NULL)
        node->next->prevp = node->prevp;
    node->prevp = &node->next;
    node->parent = NULL;
}

void xml_node_delete(struct xml_node *node)
{
    xml_release(node);
    free(node);
}

void xml_release(struct xml_node *node)
{
    struct xml_node *n;

    xml_unlink(node);
    while (node->children)
        xml_node_delete(node->children);
    n = node;
    switch (n->type) {
    case 0:
        break;
    case 1:
        xml_buf_free(&n->u.doc.buf);
        if (n->u.doc.list) {
            free(n->u.doc.list);
            n->u.doc.list = NULL;
            n->u.doc.size = 0;
        }
        break;
    case 2:
        xml_buf_free(&n->u.elem.name);
        break;
    case 3:
        xml_buf_free(&n->u.attr.name);
        xml_buf_free(&n->u.attr.value);
        break;
    case 4:
        xml_buf_free(&n->u.text.chars);
        break;
    }
}

struct xml_node *xmlcreate(void)
{
    struct xml_node *doc;

    if ((doc = xml_node_new(1)) != NULL) {
        doc->doc = doc;
        return doc;
    }
    return NULL;
}

int xmldestroy(struct xml_node *doc)
{
    if (doc->type == 1) {
        xml_node_delete(doc->doc);
        if (verbose > 7)
            MME_LOG(5, "xmldestroy", 600, 8, "Unlock mutex tid=%d", pthread_self());
        pthread_mutex_unlock(xml_mutex);
        return 0;
    }
    return -1;
}

void xmlerror(void (*fn)(const char *))
{
    xml_errfn = fn;
}

void xml_fail(sigjmp_buf env, const char *fmt, va_list ap)
{
    int err = errno;
    const char *msg;

    if (fmt == NULL)
        fmt = strerror(err);
    if (xml_errbuf != NULL || (xml_errbuf = xml_buf_new(200)) != NULL) {
        vsnprintf(xml_errbuf->data, xml_errbuf->size, fmt, ap);
        msg = xml_errbuf->data;
    } else {
        msg = fmt;
    }
    if (xml_errfn) {
        errno = err;
        xml_errfn(msg);
    }
    errno = err;
    siglongjmp(env, -1);
}

int xmlnameok(const char *name, int len)
{
    int c;

    c = *name;
    if (!isalpha(c) && c != '_' && c != ':')
        return 0;
    if ((len == 0 || --len != 0) && *++name) {
        do {
            if (!isalnum(*name) && *name != '.' && *name != '-' && *name != '_' && *name != ':')
                return 0;
            if (len != 0 && --len == 0)
                break;
        } while (*++name);
    }
    return 1;
}
