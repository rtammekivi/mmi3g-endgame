/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 memset=0x08045954 */
__asm__(".set _ZTIi, d_082a9f28");

extern "C" void *memset(void *, int, unsigned) throw();

struct sr_stream {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void seek(long long off);
};

struct pl_cells {
    char d[0x17ec];
    void load(sr_stream *p, unsigned n) throw(int) __asm__("FUN_0826bf00");
};

struct pl_hdr {
    unsigned counts;
    char pad4[0xe0];
    unsigned short cmd_off;
    unsigned short map_off;
    unsigned short cell_off;
    unsigned short pos_off;
    void load(sr_stream *p) throw(int) __asm__("FUN_0826b980");
};

struct pl_cmds {
    char d[0x41c];
    void load(sr_stream *p) throw(int) __asm__("FUN_0826bc80");
};

struct pl_map {
    unsigned char d[99];
    void load(sr_stream *p, unsigned n) throw(int) __asm__("FUN_0826be00");
};

struct pl_pos {
    unsigned d[0xff];
    void load(sr_stream *p, unsigned n) throw(int) __asm__("FUN_0826c140");
};

struct pl_pgc {
    void *vt;
    void *owner;
    pl_cells cells;
    pl_hdr hdr;
    pl_cmds cmds;
    pl_map map;
    pl_pos pos;

    void load(sr_stream *p) throw(int) __asm__("FUN_0826b720");
};

void pl_pgc::load(sr_stream *p) throw(int)
{
    hdr.load(p);
    if (hdr.cmd_off != 0) {
        p->seek(hdr.cmd_off);
        cmds.load(p);
    } else
        memset(&cmds, 0, sizeof cmds);
    if (hdr.map_off != 0) {
        p->seek(hdr.map_off);
        unsigned n = hdr.counts >> 8 & 127;
        map.load(p, n);
    } else
        memset(&map, 0, sizeof map);
    if (hdr.cell_off != 0) {
        p->seek(hdr.cell_off);
        unsigned n = hdr.counts & 0xff;
        cells.load(p, n);
    } else
        memset(&cells, 0, sizeof cells);
    if (hdr.pos_off != 0) {
        p->seek(hdr.pos_off);
        unsigned n = hdr.counts & 0xff;
        pos.load(p, n);
    } else
        memset(&pos, 0, sizeof pos);
}
