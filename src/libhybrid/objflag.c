typedef struct HGObj {
    int unk[5];
    int marked;
} HGObj;

void hgObjMark(HGObj *o)
{
    o->marked = 1;
}

int hgObjMarked(HGObj *o)
{
    return o->marked;
}
