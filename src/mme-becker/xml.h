#ifndef XML_H
#define XML_H

#include <stdarg.h>
#include <setjmp.h>
#include <ctype.h>
#include <pthread.h>
#include "mmeint.h"

struct xml_buf {
    char *data;
    int len;
    int size;
};

struct xml_node {
    unsigned type;
    struct xml_node *doc;
    struct xml_node *parent;
    struct xml_node **prevp;
    struct xml_node *next;
    struct xml_node *children;
    union {
        struct {
            struct xml_buf buf;
            struct xml_node **list;
            int size;
        } doc;
        struct {
            struct xml_node *attrs;
            struct xml_buf name;
        } elem;
        struct {
            struct xml_buf name;
            struct xml_buf value;
        } attr;
        struct {
            struct xml_buf chars;
        } text;
    } u;
};

#define xml_errbuf (*(struct xml_buf **)0x08233c88)
#define xml_tmpbuf (*(struct xml_buf **)0x08233c8c)
#define xml_parsebuf (*(struct xml_buf **)0x08233c90)
#define xml_encbuf (*(struct xml_buf **)0x08233c94)
#define xml_errfn (*(void (**)(const char *))0x08233c98)
#define XML_GT ((const char *)0x08217988)
#define xml_mutex ((pthread_mutex_t *)0x0822bd54)

void xml_buf_free(struct xml_buf *buf) __asm__("FUN_081ab5e0");
void xml_buf_delete(struct xml_buf *buf) __asm__("FUN_081ab620");
struct xml_buf *xml_buf_new(int size) __asm__("FUN_081ab660");
int xml_buf_grow(struct xml_buf *buf, int size) __asm__("FUN_081ab6c0");
int xml_buf_append(struct xml_buf *buf, const char *s, int len) __asm__("FUN_081ab720");
int xml_buf_set(struct xml_buf *buf, const char *s, int len) __asm__("FUN_081ab7a0");
struct xml_buf *xml_buf_dup(struct xml_buf *buf) __asm__("FUN_081ab7c0");
struct xml_node *xml_node_new(unsigned type) __asm__("FUN_081ab820");
void xml_unlink(struct xml_node *node);
void xml_node_delete(struct xml_node *node) __asm__("FUN_081ab980");
void xml_release(struct xml_node *node);
struct xml_node *xmlcreate(void);
int xmldestroy(struct xml_node *doc);
void xmlerror(void (*fn)(const char *));
void xml_fail(sigjmp_buf env, const char *fmt, va_list ap) __asm__("FUN_081abbc0") __attribute__((noreturn));
int xmlnameok(const char *name, int len);
int xmldecode(const char *src, int len, char *dst, int dstlen);
int xmlencode(const char *src, int len, char *dst, int dstlen);
void xml_child_add(struct xml_node *parent, struct xml_node *node);
struct xml_node *xml_add_entry(struct xml_node *parent, const char *name, int len);
int xml_add_attr(struct xml_node *elem, const char *name, const char *value);
int xml_add_chars(struct xml_node *node, const char *s, int len);
struct xml_node *xml_add_data(struct xml_node *parent, const char *name, const char *s, int len);
struct xml_node *xml_loadent(struct xml_node *cur, struct xml_buf *buf) __asm__("FUN_081ac460");
int xml_loadchars(struct xml_node *node, struct xml_buf *buf) __asm__("FUN_081ac540");
int xmlparse(struct xml_node *doc, const char *s);
int xmlloadfp(struct xml_node *doc, FILE *fp);
int xmlload(struct xml_node *doc, const char *path);
struct xml_node *load_xmlfile(const char *path);
struct xml_node *load_xmlinfodoc(const char *mountpath);
void xmldelete(struct xml_node *node);
void xmlprune(struct xml_node *node);
int xmlwrite(struct xml_node *doc, char *buf, int size);
int xmlsavefp(struct xml_node *doc, FILE *fp);
int xmlsave(struct xml_node *doc, const char *path);
struct xml_node *xmlsection(struct xml_node *node, const char *path, int create);
struct xml_node *xmldocsection(struct xml_node *doc, const char *path);
struct xml_node *xmladdsection(struct xml_node *node, const char *name);
struct xml_node *xmlgetdocsection(struct xml_node *doc, const char *path);
int xmlgetsections(struct xml_node *node, const char *path, struct xml_node **list, int max);
int xmlgetdocsections(struct xml_node *doc, const char *path, struct xml_node **list, int max);
struct xml_node **xmlgetsectionlist(struct xml_node *doc, const char *path, const char *name);
char *xmlgetdata(struct xml_node *node);
char *xmlgetfield(struct xml_node *node, const char *path);
char *xmlgetdocfield(struct xml_node *doc, const char *path);
int xmlupdatefield(struct xml_node *node, const char *path, const char *value);

#endif
