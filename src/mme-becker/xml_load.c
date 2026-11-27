#include <alloca.h>
#include "xml.h"

static int xml_parse(struct xml_node *doc, int (*get)(void *), void *arg) __asm__("FUN_081ac640");
static int xml_sgetc(void *arg) __asm__("FUN_081ac920");
static int xml_fgetc(void *arg) __asm__("FUN_081ac9a0");

static int xml_parse(struct xml_node *doc, int (*get)(void *), void *arg)
{
    struct xml_node *cur;
    int ws;
    const char *term;
    int state;
    int kind;
    int termlen;
    int c;

    if (doc->type != 1)
        return -1;
    xml_release(doc);
    if (xml_parsebuf == NULL) {
        xml_parsebuf = xml_buf_new(200);
        if (xml_parsebuf == NULL)
            return -1;
    }
    xml_parsebuf->len = 0;
    state = 0;
    ws = 1;
    cur = doc;
    term = ">";
    kind = 0;
    termlen = 0;
    while ((c = get(arg)) != -1) {
        switch (state) {
        case 0:
            if (c == '<') {
                if (!ws && cur->type == 2)
                    xml_loadchars(cur, xml_parsebuf);
                xml_parsebuf->len = 0;
                state = 1;
            }
            if (c > ' ')
                ws = 0;
            break;
        case 1:
            if (isalpha(c) || c == '_' || c == ':' || c == '/') {
                term = ">";
                termlen = kind = 1;
                state = 3;
            } else if (c == '!') {
                term = ">";
                termlen = 1;
                kind = 3;
                state = 3;
            } else if (c == '?') {
                term = "?>";
                termlen = 2;
                state = 3;
            } else if (c == '-') {
                state = 2;
            } else {
                term = ">";
                termlen = 1;
                kind = 0;
                state = 3;
            }
            break;
        case 2:
            if (c != '-') {
                term = ">";
                termlen = 1;
                kind = 0;
            } else if (xml_parsebuf->len > 2) {
                term = "-->";
                termlen = 3;
                kind = 2;
                state = 3;
            }
            break;
        case 3:
            if (c == term[termlen - 1] && xml_parsebuf->len > termlen) {
                xml_parsebuf->data[xml_parsebuf->len++] = c;
                if (memcmp(&xml_parsebuf->data[xml_parsebuf->len - termlen], term, termlen) == 0) {
                    xml_parsebuf->data[xml_parsebuf->len] = 0;
                    if (kind == 1)
                        cur = xml_loadent(cur, xml_parsebuf);
                    state = 0;
                    xml_parsebuf->len = 0;
                    ws = 1;
                    continue;
                }
            }
            if (kind == 1) {
                if (c <= ' ') {
                    if (ws)
                        continue;
                    c = ' ';
                    ws = 1;
                } else {
                    ws = 0;
                }
            }
            break;
        }
        if (xml_parsebuf->len >= xml_parsebuf->size - 5) {
            if (xml_buf_grow(xml_parsebuf, xml_parsebuf->size + 200) == -1)
                return -1;
        }
        if (c > 31 || c == '\t' || c == '\n' || c == '\f') {
            xml_parsebuf->data[xml_parsebuf->len++] = c;
            xml_parsebuf->data[xml_parsebuf->len] = 0;
        }
    }
    return 0;
}

static int xml_sgetc(void *arg)
{
    const char **p = arg;
    const char *s;
    int c;

    s = *p;
    if (*s) {
        *p = s + 1;
        c = *(unsigned char *)s;
    } else {
        c = -1;
    }
    return c;
}

int xmlparse(struct xml_node *doc, const char *s)
{
    return xml_parse(doc, xml_sgetc, &s);
}

static int xml_fgetc(void *arg)
{
    return fgetc(arg);
}

int xmlloadfp(struct xml_node *doc, FILE *fp)
{
    return xml_parse(doc, xml_fgetc, fp);
}

int xmlload(struct xml_node *doc, const char *path)
{
    FILE *fp;
    int rc;

    fp = fopen64(path, "rt");
    if (fp == NULL)
        return -1;
    xml_buf_set(&doc->u.doc.buf, path, 0);
    if (verbose > 7)
        MME_LOG(5, "xmlload", 1158, 8, "Lock mutex tid=%d", pthread_self());
    pthread_mutex_lock(xml_mutex);
    rc = xmlloadfp(doc, fp);
    fclose(fp);
    return rc;
}

struct xml_node *load_xmlfile(const char *path)
{
    struct xml_node *doc;

    if (path && (doc = xmlcreate()) != NULL) {
        if (xmlload(doc, path) != -1)
            return doc;
        xmldestroy(doc);
    }
    return NULL;
}

struct xml_node *load_xmlinfodoc(const char *mountpath)
{
    char *path;

    if (mountpath == NULL)
        return NULL;
    path = alloca(strlen(mountpath) + 20);
    if (path == NULL)
        return NULL;
        strcpy(path, mountpath);
        strcat(path, "/.FS_info./info.xml");
    return load_xmlfile(path);
}

void xmldelete(struct xml_node *node)
{
    xml_node_delete(node);
}

void xmlprune(struct xml_node *node)
{
    while (node->children)
        xml_release(node->children);
}
