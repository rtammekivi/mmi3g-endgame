#include "hg.h"

typedef struct HWGPathNode {
    char *path;
    struct HWGPathNode *next;
} HWGPathNode;

typedef struct HWGPathList {
    HWGPathNode *head;
    HWGPathNode *tail;
    void *ctx;
} HWGPathList;

typedef struct HGFontManager {
    void *ctx;
    struct HGFontFace *faces;
    int count;
    int resolution;
} HGFontManager;

typedef struct HGFontFace {
    HGFontManager *manager;
    const unsigned short *name;
    int nameLength;
    int style;
    char pad[1084 - 16];
    struct {
        int unk00;
        int unk04;
        struct HGFontFace *next;
    } links;
} HGFontFace;

typedef struct HGListEntry {
    char name[260];
    struct HGListEntry *next;
} HGListEntry;

typedef struct HGList {
    HGListEntry *head;
    int unk04;
    void *ctx;
} HGList;

extern HGList *hgListCreate(void *ctx);
extern void hgListDestroy(HGList *l);
extern void hgListScan(HGList *l, const char *path, int mode, const char *suffix);
extern char *hgPathNormalize(const char *path, void *ctx);
extern int hgCharsEqual(const unsigned short *a, int n, const unsigned short *b, int m);
extern int hgFontFaceInit(HGFontManager *m, HGFontFace *f, const char *path);
extern void hgFontFaceDestroy(HGFontFace *f);

void hgFontManagerInit(HGFontManager *m, HWGPathList *paths)
{
    HGList *list = 0;
    HGFontFace *last = 0;
    HWGPathNode *node = paths->head;
    HGListEntry *entry;
    char *path;

    m->faces = 0;
    m->count = 0;
    list = hgListCreate(m->ctx);
    if (list == 0)
        return;
    while (node != 0) {
        path = hgPathNormalize(node->path, list->ctx);
        if (path == 0)
            break;
        hgListScan(list, path, 2, ".ttf");
        entry = list->head;
        while (entry != 0) {
            HGFontFace *face = hgAlloc(m->ctx, sizeof(HGFontFace), 0, 0, 0);

            if (face == 0)
                break;
            if (hgFontFaceInit(m, face, hgStrConcat(path, entry->name, m->ctx))) {
                HGFontFace *f = m->faces;
                int found = 0;

                while (f != 0) {
                    if (hgCharsEqual(f->name, f->nameLength, face->name, face->nameLength) && f->style == face->style) {
                        hgFontFaceDestroy(face);
                        hgFree(m->ctx, face);
                        found = 1;
                        break;
                    }
                    f = f->links.next;
                }
                if (found) {
                    entry = entry->next;
                    continue;
                }
                if (last != 0)
                    last->links.next = face;
                else
                    m->faces = face;
            } else {
                hgFontFaceDestroy(face);
                hgFree(m->ctx, face);
                entry = entry->next;
                continue;
            }
            last = face;
            entry = entry->next;
            m->count++;
        }
        hgFree(m->ctx, path);
        node = node->next;
    }
    hgListDestroy(list);
}
