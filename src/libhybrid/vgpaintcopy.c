#include <string.h>

typedef struct VGIPaint {
    int unk00;
    int unk04;
    void *unk08;
    unsigned short color[4];
    float gradient[8];
    int type;
    float r;
    float g;
    float b;
    float a;
    int unk48;
    void *unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    float unk60;
    int unk64;
    void *image;
    void *unk6c;
    int unk70;
} VGIPaint;

void vgiPaintCopy(VGIPaint *to, VGIPaint *from)
{
    memset(to, 0, sizeof *to);
    to->type = from->type;
    to->color[0] = from->color[0];
    to->color[1] = from->color[1];
    to->color[2] = from->color[2];
    to->color[3] = from->color[3];
    to->r = from->r;
    to->g = from->g;
    to->b = from->b;
    to->a = from->a;
    to->unk48 = from->unk48;
    to->unk54 = 0;
    to->unk58 = 0;
    to->gradient[0] = from->gradient[0];
    to->gradient[1] = from->gradient[1];
    to->gradient[2] = from->gradient[2];
    to->gradient[3] = from->gradient[3];
    to->gradient[4] = from->gradient[4];
    to->gradient[5] = from->gradient[5];
    to->gradient[6] = from->gradient[6];
    to->gradient[7] = from->gradient[7];
    to->unk60 = from->unk60;
    to->unk64 = from->unk64;
    to->image = from->image;
    to->unk6c = from->unk6c;
    to->unk5c = from->unk5c;
    to->unk50 = from->unk50;
    to->unk70 = from->unk70;
}
