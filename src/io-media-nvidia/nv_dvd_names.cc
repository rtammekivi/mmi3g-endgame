/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: sprintf=0x8045aec */
extern "C" int sprintf(char *, const char *, ...);

struct hg_slots {
    char pad0[60];
    int n;
    char pad64[68 - 64];
    void *p[1];
};

struct hg_render {
    char pad0[0x343fc];
    hg_slots slots;
};

void hg_free(void *p) __asm__("FUN_0816ff20");

void hg_render_fini(hg_render *r) __asm__("FUN_0825a860");
void hg_render_fini(hg_render *r)
{
    for (int i = 0; i < r->slots.n; i++)
        hg_free(r->slots.p[i]);
    r->slots.n = 0;
}

extern const char hg_vts_ifo[] __asm__("s_082bfd84");
extern const char hg_vmg_ifo[] __asm__("s_082bfd98");
extern const char hg_vts_bup[] __asm__("s_082bfda8");
extern const char hg_vmg_bup[] __asm__("s_082bfdbc");
extern const char hg_vmg_vob[] __asm__("s_082bfdcc");
extern const char hg_vts_menu_vob[] __asm__("s_082bfddc");
extern const char hg_vts_vob[] __asm__("s_082bfdf0");
extern const char hg_amg_vob[] __asm__("s_082bfe04");
extern const char hg_sv_vob[] __asm__("s_082bfe14");
extern const char hg_sv_ifo[] __asm__("s_082bfe24");
extern const char hg_pp_ifo[] __asm__("s_082bfe34");
extern const char hg_ats_ifo[] __asm__("s_082bfe44");
extern const char hg_amg_ifo[] __asm__("s_082bfe58");
extern const char hg_sv_bup[] __asm__("s_082bfe68");
extern const char hg_ats_bup[] __asm__("s_082bfe78");
extern const char hg_amg_bup[] __asm__("s_082bfe8c");
extern const char hg_ats_aob[] __asm__("s_082bfe9c");

void hg_ifo_name0(char *buf, const char *dir, int vts) __asm__("FUN_0825a8c0");
void hg_ifo_name0(char *buf, const char *dir, int vts)
{
    if (vts)
        sprintf(buf, hg_vts_ifo, dir, vts);
    else
        sprintf(buf, hg_vmg_ifo, dir);
}

void hg_ifo_name(char *buf, const char *dir, int vts) __asm__("FUN_0825a900");
void hg_ifo_name(char *buf, const char *dir, int vts)
{
    if (vts)
        sprintf(buf, hg_vts_ifo, dir, vts);
    else
        sprintf(buf, hg_vmg_ifo, dir);
}

void hg_bup_name0(char *buf, const char *dir, int vts) __asm__("FUN_0825a940");
void hg_bup_name0(char *buf, const char *dir, int vts)
{
    if (vts)
        sprintf(buf, hg_vts_bup, dir, vts);
    else
        sprintf(buf, hg_vmg_bup, dir);
}

void hg_bup_name(char *buf, const char *dir, int vts) __asm__("FUN_0825a980");
void hg_bup_name(char *buf, const char *dir, int vts)
{
    if (vts)
        sprintf(buf, hg_vts_bup, dir, vts);
    else
        sprintf(buf, hg_vmg_bup, dir);
}

void hg_vob_name(char *buf, const char *dir, int type, int vts, int part) __asm__("FUN_0825a9c0");
void hg_vob_name(char *buf, const char *dir, int type, int vts, int part)
{
    switch (type) {
    case 3:
        sprintf(buf, hg_vmg_vob, dir);
        break;
    case 4:
        sprintf(buf, hg_vts_menu_vob, dir, vts);
        break;
    case 5:
        sprintf(buf, hg_vts_vob, dir, vts, part);
        break;
    case 6:
        sprintf(buf, hg_amg_vob, dir);
        break;
    case 7:
        if (vts != 0)
            sprintf(buf, hg_vts_vob, dir, vts, part);
        else
            sprintf(buf, hg_sv_vob, dir);
        break;
    default:
        buf[0] = 0;
        break;
    }
}

void hg_vob_name2(char *buf, const char *dir, int type, int vts, int part) __asm__("FUN_0825aaa0");
void hg_vob_name2(char *buf, const char *dir, int type, int vts, int part)
{
    switch (type) {
    case 3:
        sprintf(buf, hg_vmg_vob, dir);
        break;
    case 4:
        sprintf(buf, hg_vts_menu_vob, dir, vts);
        break;
    case 5:
        sprintf(buf, hg_vts_vob, dir, vts, part);
        break;
    case 6:
        sprintf(buf, hg_amg_vob, dir);
        break;
    case 7:
        if (vts != 0)
            sprintf(buf, hg_vts_vob, dir, vts, part);
        else
            sprintf(buf, hg_sv_vob, dir);
        break;
    default:
        buf[0] = 0;
        break;
    }
}

void hg_aifo_name(char *buf, const char *dir, int ats) __asm__("FUN_0825ab80");
void hg_aifo_name(char *buf, const char *dir, int ats)
{
    if (ats == 0x5356)
        sprintf(buf, hg_sv_ifo, dir);
    else if (ats == 0x5050)
        sprintf(buf, hg_pp_ifo, dir);
    else if (ats)
        sprintf(buf, hg_ats_ifo, dir, ats);
    else
        sprintf(buf, hg_amg_ifo, dir);
}

void hg_aifo_name2(char *buf, const char *dir, int ats) __asm__("FUN_0825ac00");
void hg_aifo_name2(char *buf, const char *dir, int ats)
{
    if (ats == 0x5356)
        sprintf(buf, hg_sv_ifo, dir);
    else if (ats == 0x5050)
        sprintf(buf, hg_pp_ifo, dir);
    else if (ats)
        sprintf(buf, hg_ats_ifo, dir, ats);
    else
        sprintf(buf, hg_amg_ifo, dir);
}

void hg_abup_name(char *buf, const char *dir, int ats) __asm__("FUN_0825ac80");
void hg_abup_name(char *buf, const char *dir, int ats)
{
    if (ats == 0x5356)
        sprintf(buf, hg_sv_bup, dir);
    else if (ats)
        sprintf(buf, hg_ats_bup, dir, ats);
    else
        sprintf(buf, hg_amg_bup, dir);
}

void hg_abup_name2(char *buf, const char *dir, int ats) __asm__("FUN_0825acc0");
void hg_abup_name2(char *buf, const char *dir, int ats)
{
    if (ats == 0x5356)
        sprintf(buf, hg_sv_bup, dir);
    else if (ats)
        sprintf(buf, hg_ats_bup, dir, ats);
    else
        sprintf(buf, hg_amg_bup, dir);
}

void hg_aob_name(char *buf, const char *dir, int type, int ats, int part) __asm__("FUN_0825ad00");
void hg_aob_name(char *buf, const char *dir, int type, int ats, int part)
{
    if (type == 7)
        sprintf(buf, hg_ats_aob, dir, ats, part);
    else
        buf[0] = 0;
}

void hg_aob_name2(char *buf, const char *dir, int type, int ats, int part) __asm__("FUN_0825ad40");
void hg_aob_name2(char *buf, const char *dir, int type, int ats, int part)
{
    if (type == 7)
        sprintf(buf, hg_ats_aob, dir, ats, part);
    else
        buf[0] = 0;
}

char *hg_name_str(char *buf) __asm__("FUN_0825ad80");
char *hg_name_str(char *buf)
{
    return buf;
}
