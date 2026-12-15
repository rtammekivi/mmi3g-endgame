/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

struct GdmChan {
    int f0;
    int f4;
    int f8;
    int f12;
    struct GdmData *ctx;
};

struct GdmPending {
    int id;
    char *data;
    int timeout;
    struct GdmPending *next;
};

struct GcfHdr {
    int f0;
    int f4;
    int id;
    int f12;
    char **name;
};

int GCFParse_ParseHeader(void *parser, const char *text, struct GcfHdr **result);
int GCFParse_FreeGCFStruct(void *parser, struct GcfHdr *msg);
unsigned int StarRec_PAL_strlen(const char *s);
void *internStarRec_PAL_malloc(unsigned int n);
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
char *StarRec_PAL_strcpy(char *d, const char *s);
int GcfGdmData_GetF52(struct GdmData *d, void **out) __asm__("FUN_0804e9fc");
int GcfGdmData_GetF68(struct GdmData *d, struct GdmPending **out) __asm__("FUN_0804f0a8");

void GcfGdm_AddPending(struct GdmChan *c, const char *text, int timeout) __asm__("FUN_0804c350");

void GcfGdm_AddPending(struct GdmChan *c, const char *text, int timeout)
{
    struct GdmPending *p = 0;
    int found = 0;
    struct GdmPending *n = 0;
    struct GcfHdr *hdr = 0;
    void *parser = 0;
    struct GdmData *d;
    char *name;

    if (c == 0)
        return;
    d = c->ctx;
    GcfGdmData_GetF52(d, &parser);
    if (GCFParse_ParseHeader(parser, text, &hdr) != 0)
        return;
    name = internStarRec_PAL_malloc(StarRec_PAL_strlen(*hdr->name) + 1);
    if (name != 0) {
        StarRec_PAL_strcpy(name, *hdr->name);
        if (timeout != -1)
            timeout += 1000;
        GcfGdmData_GetF68(d, &p);
        while (p != 0 && found != 1) {
            if (p->id < 0) {
                p->timeout = timeout;
                found = 1;
                p->data = name;
                p->id = hdr->id;
            } else {
                p = p->next;
            }
        }
        if (found != 1) {
            n = internStarRec_PAL_calloc(1, 16);
            if (n != 0) {
                n->timeout = timeout;
                n->data = name;
                n->id = hdr->id;
                n->next = 0;
            }
            GcfGdmData_GetF68(d, &p);
            while (p->next != 0)
                p = p->next;
            p->next = n;
        }
    }
    GCFParse_FreeGCFStruct(parser, hdr);
}
