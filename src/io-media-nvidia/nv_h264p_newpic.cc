/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fy_sps {
    char pad0[0x15c];
    int poc_type;
};

struct fy_slice {
    int x0;
    int x4;
    int x8;
    int pps_id;
    int frame_num;
    int field_pic;
    int bottom_field;
    int idr_pic_id;
    int poc_lsb;
    int delta_poc_bottom;
    int delta_poc0;
    int delta_poc1;
    char pad0[0xc14 - 48];
    int nal_ref_idc;
    int nal_unit_type;
};

struct fy_ctx {
    char pad0[0x7114];
    fy_sps *sps;
};

struct fy_parser {
    char pad0[68];
    fy_ctx ctx;
};

int fy_new_picture(fy_parser *p, const fy_slice *a, const fy_slice *b) __asm__("FUN_081d3e80");

int fy_new_picture(fy_parser *p, const fy_slice *a, const fy_slice *b)
{
    if (!a || !b)
        return 1;
    if (a->frame_num != b->frame_num)
        return 1;
    if (a->pps_id != b->pps_id)
        return 1;
    if (a->field_pic != b->field_pic)
        return 1;
    if (a->bottom_field != b->bottom_field)
        return 1;
    if (a->nal_ref_idc != b->nal_ref_idc && (a->nal_ref_idc == 0 || b->nal_ref_idc == 0))
        return 1;
    fy_ctx *c = &p->ctx;
    if (c->sps->poc_type == 0 && (a->poc_lsb != b->poc_lsb || a->delta_poc_bottom != b->delta_poc_bottom))
        return 1;
    if (c->sps->poc_type == 1 && (a->delta_poc0 != b->delta_poc0 || a->delta_poc1 != b->delta_poc1))
        return 1;
    if (a->nal_unit_type != b->nal_unit_type && (a->nal_unit_type == 5 || b->nal_unit_type == 5))
        return 1;
    if (a->nal_unit_type == 5 && b->nal_unit_type == 5 && a->idr_pic_id != b->idr_pic_id)
        return 1;
    return 0;
}
