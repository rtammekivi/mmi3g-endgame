#include <dirent.h>
#include <sys/stat.h>
#include "hg.h"

typedef struct HGNode {
    char unk00[0x104];
    struct HGNode *next;
} HGNode;

typedef struct HGList {
    HGNode *head;
    int count;
    void *ctx;
} HGList;

void hgListClear(HGList *l)
{
    HGNode *n = l->head;

    while (n != 0) {
        HGNode *cur = n;

        n = n->next;
        hgFree(l->ctx, cur);
    }
    l->head = 0;
    l->count = 0;
}

HGList *hgListCreate(void *ctx)
{
    HGList *l = hgAlloc(ctx, sizeof(HGList), 0, 0, 0);

    if (l == 0)
        return 0;
    l->head = 0;
    l->count = 0;
    l->ctx = ctx;
    return l;
}

__asm__(".section .rodata\n\t.align 2\n\t.string \"error with clock\"\n\t.text");

void hgListScan(HGList *l, const char *path, int mode, const char *suffix)
{
    struct stat st;
    char *dir;
    HGNode *last = 0;
    DIR *d;
    struct dirent *e;
    int z;

    __asm__ ("" : : "r" (path));
    hgListClear(l);
    dir = hgStrDup(path, l->ctx);
    if (dir == 0)
        return;
    if (!hgStrAppend(&dir, ".", l->ctx)) {
        hgFree(l->ctx, dir);
        return;
    }
    d = opendir(dir);
    hgFree(l->ctx, dir);
    if (d == 0)
        return;
    while ((e = readdir(d)) != 0) {
        char *full = hgStrConcat(path, e->d_name, l->ctx);
        const char *name;
        HGNode *n;

        if (full != 0 && lstat(full, &st) == 0) {
            if ((mode == 1 && !S_ISDIR(st.st_mode)) || (mode == 2 && !S_ISREG(st.st_mode))) {
                hgFree(l->ctx, full);
                continue;
            }
        }
        hgFree(l->ctx, full);
        name = e->d_name;
        if (!hgStrEndsWith(name, suffix))
            continue;
        n = hgAlloc(l->ctx, sizeof(HGNode), 0, 0, z = 0);
        __asm__ ("" : "+r" (z));
        if (n == 0)
            break;
        if (hgStrLen(name) > 0x103)
            continue;
        hgStrCpy(n->unk00, name);
        n->next = (HGNode *)z;
        if (last != 0)
            last->next = n;
        else
            l->head = n;
        l->count++;
        last = n;
    }
    closedir(d);
}

void hgListDestroy(HGList *l)
{
    hgListClear(l);
    hgFree(l->ctx, l);
}
