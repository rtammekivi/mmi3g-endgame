/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 _ZdlPv=0x08045420 */
extern "C" void *memset(void *d, int c, unsigned int n);
void operator delete(void *p) throw();

struct CNvAsfParser {
    unsigned LenSize(unsigned type) __asm__("FUN_08120420");
};

unsigned CNvAsfParser::LenSize(unsigned type)
{
    switch (type) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 4;
    }
    return 0;
}

struct NvAsfSink {
    void *const *vt;
};

extern void *const nv_asf_sink_vt[] __asm__("nv_asf_sink_vt");

int nv_asf_sink_notimpl(NvAsfSink *s) __asm__("FUN_081204c0");
int nv_asf_sink_notimpl(NvAsfSink *s)
{
    return 0x8000000c;
}

int nv_asf_sink_slot4(NvAsfSink *s) __asm__("FUN_081204e0");
int nv_asf_sink_slot4(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot5(NvAsfSink *s) __asm__("FUN_08120500");
int nv_asf_sink_slot5(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot6(NvAsfSink *s) __asm__("FUN_08120520");
int nv_asf_sink_slot6(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot7(NvAsfSink *s) __asm__("FUN_08120540");
int nv_asf_sink_slot7(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot8(NvAsfSink *s) __asm__("FUN_08120560");
int nv_asf_sink_slot8(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot9(NvAsfSink *s) __asm__("FUN_08120580");
int nv_asf_sink_slot9(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot10(NvAsfSink *s) __asm__("FUN_081205a0");
int nv_asf_sink_slot10(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot11(NvAsfSink *s) __asm__("FUN_081205c0");
int nv_asf_sink_slot11(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot12(NvAsfSink *s) __asm__("FUN_081205e0");
int nv_asf_sink_slot12(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot13(NvAsfSink *s) __asm__("FUN_08120600");
int nv_asf_sink_slot13(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot14(NvAsfSink *s) __asm__("FUN_08120620");
int nv_asf_sink_slot14(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot15(NvAsfSink *s) __asm__("FUN_08120640");
int nv_asf_sink_slot15(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot16(NvAsfSink *s) __asm__("FUN_08120660");
int nv_asf_sink_slot16(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot17(NvAsfSink *s) __asm__("FUN_08120680");
int nv_asf_sink_slot17(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot18(NvAsfSink *s) __asm__("FUN_081206a0");
int nv_asf_sink_slot18(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot19(NvAsfSink *s) __asm__("FUN_081206c0");
int nv_asf_sink_slot19(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot20(NvAsfSink *s) __asm__("FUN_081206e0");
int nv_asf_sink_slot20(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot21(NvAsfSink *s) __asm__("FUN_08120700");
int nv_asf_sink_slot21(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot22(NvAsfSink *s) __asm__("FUN_08120720");
int nv_asf_sink_slot22(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot23(NvAsfSink *s) __asm__("FUN_08120740");
int nv_asf_sink_slot23(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot24(NvAsfSink *s) __asm__("FUN_08120760");
int nv_asf_sink_slot24(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot25(NvAsfSink *s) __asm__("FUN_08120780");
int nv_asf_sink_slot25(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot26(NvAsfSink *s) __asm__("FUN_081207a0");
int nv_asf_sink_slot26(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot27(NvAsfSink *s) __asm__("FUN_081207c0");
int nv_asf_sink_slot27(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot28(NvAsfSink *s) __asm__("FUN_081207e0");
int nv_asf_sink_slot28(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot29(NvAsfSink *s) __asm__("FUN_08120800");
int nv_asf_sink_slot29(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot30(NvAsfSink *s) __asm__("FUN_08120820");
int nv_asf_sink_slot30(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot31(NvAsfSink *s) __asm__("FUN_08120840");
int nv_asf_sink_slot31(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot32(NvAsfSink *s) __asm__("FUN_08120860");
int nv_asf_sink_slot32(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot33(NvAsfSink *s) __asm__("FUN_08120880");
int nv_asf_sink_slot33(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot34(NvAsfSink *s) __asm__("FUN_081208a0");
int nv_asf_sink_slot34(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot35(NvAsfSink *s) __asm__("FUN_081208c0");
int nv_asf_sink_slot35(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot36(NvAsfSink *s) __asm__("FUN_081208e0");
int nv_asf_sink_slot36(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot37(NvAsfSink *s) __asm__("FUN_08120900");
int nv_asf_sink_slot37(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot38(NvAsfSink *s) __asm__("FUN_08120920");
int nv_asf_sink_slot38(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot39(NvAsfSink *s) __asm__("FUN_08120940");
int nv_asf_sink_slot39(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot40(NvAsfSink *s) __asm__("FUN_08120960");
int nv_asf_sink_slot40(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot41(NvAsfSink *s) __asm__("FUN_08120980");
int nv_asf_sink_slot41(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot42(NvAsfSink *s) __asm__("FUN_081209a0");
int nv_asf_sink_slot42(NvAsfSink *s)
{
    return 0;
}

int nv_asf_sink_slot43(NvAsfSink *s) __asm__("FUN_081209c0");
int nv_asf_sink_slot43(NvAsfSink *s)
{
    return 0;
}

void nv_asf_sink_dtor(NvAsfSink *s) __asm__("FUN_081209e0");
void nv_asf_sink_dtor(NvAsfSink *s)
{
    s->vt = nv_asf_sink_vt;
}

void nv_asf_sink_delete(NvAsfSink *s) __asm__("FUN_08120a00");
void nv_asf_sink_delete(NvAsfSink *s)
{
    s->vt = nv_asf_sink_vt;
    operator delete(s);
}

struct NvEsInfo {
    char b[88];
};

void nv_es_info_ctor2(NvEsInfo *i) __asm__("FUN_08120a20");
void nv_es_info_ctor2(NvEsInfo *i)
{
    memset(i, 0, sizeof *i);
}

void nv_es_info_ctor(NvEsInfo *i) __asm__("FUN_08120a40");
void nv_es_info_ctor(NvEsInfo *i)
{
    memset(i, 0, sizeof *i);
}

NvEsInfo *nv_es_info_assign(NvEsInfo *i, const NvEsInfo *o) __asm__("FUN_08120aa0");

void nv_es_info_copy2(NvEsInfo *i, const NvEsInfo *o) __asm__("FUN_08120a60");
void nv_es_info_copy2(NvEsInfo *i, const NvEsInfo *o)
{
    nv_es_info_assign(i, o);
}

void nv_es_info_copy(NvEsInfo *i, const NvEsInfo *o) __asm__("FUN_08120a80");
void nv_es_info_copy(NvEsInfo *i, const NvEsInfo *o)
{
    nv_es_info_assign(i, o);
}

__asm__(".set nv_asf_sink_vt, d_082b1ea3 + 0x3f9");
