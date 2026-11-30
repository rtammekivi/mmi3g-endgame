/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 memset=0x08045954 */
__asm__(".set _ZTIi, d_082a9f28");

extern "C" void *memset(void *, int, unsigned) throw();

struct sr_stream;

struct al_hdr {
    unsigned cat;
    unsigned time;
    unsigned short prg;
    unsigned short cell;
    unsigned short still;
    void load(sr_stream *p) throw(int) __asm__("FUN_0826fb20");
};

struct al_prg {
    unsigned d[6];
    void load(sr_stream *p) throw(int) __asm__("FUN_0826fc60");
};

struct al_cell {
    unsigned d[3];
    void load(sr_stream *p) throw(int) __asm__("FUN_0826fdc0");
};

struct al_still {
    unsigned char x0;
    unsigned char x1;
    unsigned short s;
    unsigned short e;
    void load(sr_stream *p) throw(int) __asm__("FUN_0826fee0");
};

struct al_ent {
    unsigned d[3];
    void load(sr_stream *p) throw(int) __asm__("FUN_08270000");
};

struct al_info {
    void *vt;
    void *owner;
    al_hdr hdr;
    al_prg prg[99];
    al_cell cell[255];
    al_still still[99];
    al_ent ent[1604];

    void load(sr_stream *p) throw(int) __asm__("FUN_0826f8a0");
};

void al_info::load(sr_stream *const p) throw(int)
{
    unsigned i = 0;
    hdr.load(p);
    memset(prg, 0, sizeof prg);
    memset(cell, 0, sizeof cell);
    memset(still, 0, sizeof still);
    memset(ent, 0, sizeof ent);
    unsigned np = hdr.cat >> 8 & 127;
    for (; i < np; i++)
        prg[i].load(p);
    unsigned nc = hdr.cat & 0xff;
    for (unsigned j = 0; j < nc; j++)
        cell[j].load(p);
    for (i = 0; i < np; i++)
        still[i].load(p);
    if (np) {
        unsigned ne = (still[np - 1].e - np * 6 + 1) / 10;
        if (ne <= 1604)
            for (unsigned j = 0; j < ne; j++)
                ent[j].load(p);
    }
}
