typedef struct VGIChainHead {
    void *first;
    void *unk04;
} VGIChainHead;

typedef struct VGIChainList {
    int unk00[3];
    VGIChainHead *head;
    int unk10;
    int unk14;
} VGIChainList;

extern void vgiChainFree(void *p);

void vgiChainListReset(VGIChainList *l)
{
    if (l->head != 0) {
        if (l->head->first != 0) {
            vgiChainFree(l->head->first);
            l->head->first = 0;
        }
        l->head->unk04 = 0;
        l->unk10 = 1;
    }
    l->unk14 = 0;
}
