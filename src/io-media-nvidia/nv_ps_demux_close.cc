/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 _ZdaPv=0x08045984 */

struct psdc_sub {
    void Close() __asm__("FUN_081e6140");
    int Start() __asm__("FUN_081e6a20");
    void Update(unsigned idx, unsigned val) __asm__("FUN_081e7fa0");
    int Stop() __asm__("FUN_081e82a0");
};

struct psdc_sub2 {
    void Close() __asm__("FUN_081d5020");
};

struct psdc_obj {
    virtual ~psdc_obj();
};

struct psdc_buf {
    int x0;
};

struct psdc_ent {
    char pad0[132];
    unsigned char *data;
};

struct psdc_state {
    char pad0[0x40];
    psdc_obj *obj;
    char pad44[0x4ef8 - 0x44];
    unsigned char *b4f3c;
    char pad4efc[8];
    int started;
    char pad4f08[8];
    unsigned char *b4f54;
    unsigned char *b4f58;
    unsigned char *b4f5c;
    char pad4f1c[0x4fb8 - 0x4f1c];
    psdc_sub sub;
    char pad4fb9[0x6c28 - 0x4fb9];
    psdc_sub2 sub2;
    char pad6c29[0x6c68 - 0x6c29];
    int f6cac;
    char pad6c6c[0x6c94 - 0x6c6c];
    psdc_buf *bufs[32];
    psdc_ent *ents[256];
    char pad7114[0x7d5c - 0x7114];
    unsigned char *b7da0;
    char pad7d60[8];
    unsigned params[11];

    inline void Reset() __attribute__((always_inline));
    inline void SetParam(unsigned idx, unsigned val) __attribute__((always_inline));
};

inline void psdc_state::Reset()
{
    int i;

    for (i = 0; i < 32; i++) {
        if (bufs[i]) {
            delete bufs[i];
            bufs[i] = 0;
        }
    }
    for (i = 0; i < 256; i++) {
        if (ents[i]) {
            if (ents[i]->data) {
                delete[] ents[i]->data;
                ents[i]->data = 0;
            }
            delete ents[i];
            ents[i] = 0;
        }
    }
    delete[] b7da0;
    b7da0 = 0;
    delete[] b4f3c;
    b4f3c = 0;
    f6cac = 0;
    if (b4f54) {
        b4f54 -= 224;
        delete[] b4f54;
        b4f54 = 0;
    }
    if (b4f58) {
        delete[] b4f58;
        b4f58 = 0;
    }
    if (b4f5c) {
        b4f5c -= 8;
        delete[] b4f5c;
        b4f5c = 0;
    }
    delete obj;
    obj = 0;
}

inline void psdc_state::SetParam(unsigned idx, unsigned val)
{
    params[idx] = val;
}

struct psdc_demux {
    void *vptr;
    char pad4[0x44 - 4];
    psdc_state st;

    void Close() __asm__("FUN_081cea20");
    int Start() __asm__("FUN_081cec40");
    int SetParam(unsigned idx, unsigned val) __asm__("FUN_081cec60");
    int Stop() __asm__("FUN_081ceca0");
};

void psdc_demux::Close()
{
    st.sub.Close();
    st.sub2.Close();
    st.Reset();
}

int psdc_demux::Start()
{
    st.started = 1;
    return st.sub.Start();
}

int psdc_demux::SetParam(unsigned idx, unsigned val)
{
    if (idx <= 10)
        st.SetParam(idx, val);
    st.sub.Update(idx, val);
    return 0;
}

int psdc_demux::Stop()
{
    return st.sub.Stop();
}
