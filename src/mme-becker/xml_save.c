#include "xml.h"

struct xml_writer {
    int (*write)(void *arg, const char *s, int len);
    void *arg;
    int indent;
    int total;
    sigjmp_buf env;
};

struct xml_sbuf {
    char *p;
    int left;
};

static void xml_wfail(struct xml_writer *w, const char *fmt, ...) __asm__("FUN_081acc60") __attribute__((noreturn));
static void xml_write(struct xml_writer *w, const char *s, int len) __asm__("FUN_081acce0");
static void xml_write_buf(struct xml_writer *w, struct xml_buf *buf) __asm__("FUN_081ace00");
static void xml_write_encoded(struct xml_writer *w, struct xml_buf *buf) __asm__("FUN_081ace20");
static void xml_write_elem(struct xml_writer *w, struct xml_node *node) __asm__("FUN_081acfc0");
static void xml_write_chars(struct xml_writer *w, struct xml_node *node) __asm__("FUN_081ad1c0");
static void xml_write_doc(struct xml_writer *w, struct xml_node *doc) __asm__("FUN_081ad200");
static void xml_write_node(struct xml_writer *w, struct xml_node *node) __asm__("FUN_081ad260");
static int xml_output(struct xml_node *doc, int (*write)(void *, const char *, int), void *arg) __asm__("FUN_081ad340");
static int xml_swrite(void *arg, const char *s, int len) __asm__("FUN_081ad3c0");
static int xml_fwrite(void *arg, const char *s, int len) __asm__("FUN_081ad460");

static void xml_wfail(struct xml_writer *w, const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    xml_fail(w->env, fmt, ap);
}

static void xml_write(struct xml_writer *w, const char *s, int len)
{
    const char *p;
    int n;
    unsigned k;

    if (len == 0)
        len = strlen(s);
    while (len != 0) {
        for (p = s, n = 0; *p && n < len; p++, n++) {
            if (w->indent && *p == '\n') {
                n++;
                break;
            }
        }
        if (n == 0)
            break;
        n = w->write(w->arg, s, n);
        if (n == -1)
            xml_wfail(w, NULL);
        w->total += n;
        s += n;
        len -= n;
        if (n && s[-1] == '\n') {
            char pad[30] = "                             ";

            for (n = 0; n < w->indent; n += k) {
                k = w->indent - n;
                if (k > 29)
                    k = 29;
                xml_write(w, pad, k);
            }
        }
    }
}

static void xml_write_buf(struct xml_writer *w, struct xml_buf *buf)
{
    xml_write(w, buf->data, buf->len);
}

static void xml_write_encoded(struct xml_writer *w, struct xml_buf *buf)
{
    char *p;
    int dup;
    int n;

    if (xml_encbuf == NULL) {
        xml_encbuf = xml_buf_new(buf->len + 200);
        if (xml_encbuf == NULL)
            xml_wfail(w, "no memory\n");
    }
    if (buf->len > xml_encbuf->size - 1)
        xml_buf_grow(xml_encbuf, buf->len + 200);
    xml_encbuf->len = 0;
    dup = 0;
    for (;;) {
        n = xmlencode(buf->data, buf->len, xml_encbuf->data, xml_encbuf->size - 1);
        if (n == -1) {
            if (dup || (buf = xml_buf_dup(buf)) == NULL)
                xml_wfail(w, "no memory\n");
            for (p = buf->data; *p; p++) {
                if ((unsigned char)(*p - ' ') > 94 && *p != '\n' && *p != '\r' && *p != '\t')
                    *p = '~';
            }
            dup = 1;
            continue;
        }
        if (n < xml_encbuf->size - 1) {
            xml_encbuf->data[n] = 0;
            xml_encbuf->len = n;
            break;
        }
        if (xml_buf_grow(xml_encbuf, n + 200) == -1)
            xml_wfail(w, "no memory\n");
    }
    xml_write(w, xml_encbuf->data, xml_encbuf->len);
    if (dup)
        xml_buf_delete(buf);
}

static void xml_write_elem(struct xml_writer *w, struct xml_node *node)
{
    struct xml_node *n;
    int nested;

    if (node->u.elem.name.len == 0)
        xml_wfail(w, "ent without string");
    xml_write(w, "\n<", 2);
    w->indent += 2;
    xml_write_buf(w, &node->u.elem.name);
    for (n = node->u.elem.attrs; n; n = n->next) {
        if (n->type != 3)
            xml_wfail(w, "bad attr in ent list");
        if (n->u.attr.name.len) {
            xml_write(w, " ", 1);
            xml_write_buf(w, &n->u.attr.name);
            if (n->u.attr.value.len) {
                xml_write(w, "=\"", 2);
                xml_write_encoded(w, &n->u.attr.value);
                xml_write(w, "\"", 1);
            }
        }
    }
    if (node->children) {
        nested = 0;
        xml_write(w, XML_GT, 1);
        for (n = node->children; n; n = n->next) {
            if (n->type == 2) {
                nested++;
                break;
            }
        }
        for (n = node->children; n; n = n->next) {
            if (nested && n->type != 2)
                xml_write(w, "\n", 1);
            xml_write_node(w, n);
        }
        w->indent -= 2;
        if (nested)
            xml_write(w, "\n", 1);
        xml_write(w, "</", 2);
        xml_write_buf(w, &node->u.elem.name);
        xml_write(w, XML_GT, 1);
    } else {
        xml_write(w, "/>", 3);
        w->indent -= 2;
    }
}

static void xml_write_chars(struct xml_writer *w, struct xml_node *node)
{
    if (node->u.text.chars.len == 0)
        xml_wfail(w, "chr without string");
    xml_write_encoded(w, &node->u.text.chars);
}

static void xml_write_doc(struct xml_writer *w, struct xml_node *doc)
{
    struct xml_node *n;

    xml_write(w, "<?xml version=\"1.0\" standalone=\"yes\"?>", 0);
    for (n = doc->children; n; n = n->next)
        xml_write_node(w, n);
    xml_write(w, "\n", 1);
}

static void xml_write_node(struct xml_writer *w, struct xml_node *node)
{
    switch (node->type) {
    case 1:
        xml_write_doc(w, node);
        break;
    case 2:
        xml_write_elem(w, node);
        break;
    case 4:
        xml_write_chars(w, node);
        break;
    default:
        xml_wfail(w, "unhandled node");
    }
}

static int xml_output(struct xml_node *doc, int (*write)(void *, const char *, int), void *arg)
{
    struct xml_writer w;
    int rc;

    if (doc->type != 1)
        return -1;
    memset(&w, 0, sizeof w);
    w.write = write;
    w.arg = arg;
    rc = _setjmp(w.env);
    if (rc == 0) {
        xml_write_node(&w, doc);
        rc = w.total;
    }
    return rc;
}

static int xml_swrite(void *arg, const char *s, int len)
{
    struct xml_sbuf *sb = arg;
    int n;

    if (sb->left) {
        n = sb->left;
        if (n > len)
            n = len;
        memcpy(sb->p, s, n);
        sb->p += n;
        *sb->p = 0;
        sb->left -= n;
    }
    return len;
}

int xmlwrite(struct xml_node *doc, char *buf, int size)
{
    struct xml_sbuf sb;

    sb.p = buf;
    sb.left = size;
    if (size) {
        sb.left = size - 1;
        *buf = 0;
    }
    return xml_output(doc, xml_swrite, &sb);
}

static int xml_fwrite(void *arg, const char *s, int len)
{
    return fwrite(s, 1, len, arg);
}

int xmlsavefp(struct xml_node *doc, FILE *fp)
{
    return xml_output(doc, xml_fwrite, fp);
}

int xmlsave(struct xml_node *doc, const char *path)
{
    FILE *fp;
    int rc;

    if (path == NULL && *path == 0) {
        path = doc->u.doc.buf.data;
        if (path == NULL || *path == 0)
            return -1;
    }
    fp = fopen64(path, "wt");
    if (fp == NULL)
        return -1;
    rc = xmlsavefp(doc, fp);
    fclose(fp);
    return rc;
}
