extern void hgObjMark(void *o);

typedef struct VGISlotState {
    char pad[60];
    int budget;
    int index;
} VGISlotState;

typedef struct VGISlots {
    char pad0[0xb8];
    void *slots[16];
    int count;
    char pad1[0x17c - 0xfc];
    VGISlotState state;
    char pad2[0x238 - 0x17c - sizeof(VGISlotState)];
    void *marked;
} VGISlots;

void *vgiSlotNext(VGISlots *s)
{
    if (s->state.budget > 0)
        s->state.budget--;
    else
        hgObjMark(s->marked);
    s->state.index = s->state.index >= s->count - 1 ? 0 : s->state.index + 1;
    return s->slots[s->state.index];
}
