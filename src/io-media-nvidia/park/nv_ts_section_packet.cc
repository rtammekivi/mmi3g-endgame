/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
struct CNvBitReader {
    CNvBitReader(const unsigned char *p, unsigned len);
    ~CNvBitReader();
    unsigned Read(int bits) __asm__("FUN_082318a0");
    void Skip(int bits) __asm__("FUN_08231960");
    unsigned Tell() __asm__("FUN_082319a0");
    char d[20];
};

__asm__(".set _ZN12CNvBitReaderC1EPKhj, FUN_08231840\n"
        ".set _ZN12CNvBitReaderD1Ev, FUN_08231880");

struct CNvTransportPacket {
    int x0;
    int start;
    int x8;
    int pid;
    int x10;
    int x14;
    int cc;
    int x1c[5];
    unsigned len;
    const unsigned char *payload;
};

struct CNvTransportSectionFilter {
    virtual void key();
    void Append(const unsigned char *data, unsigned len) __asm__("FUN_081a6300");
    void OnPacket(CNvTransportPacket *p) __asm__("FUN_081a6020");
    unsigned char buf[0x1800];
    unsigned fill;
    int pid;
    int cc;
    unsigned start;
    unsigned table_id;
    unsigned syntax;
    unsigned length;
    unsigned version;
    unsigned current;
    unsigned number;
    unsigned last;
};

void CNvTransportSectionFilter::OnPacket(CNvTransportPacket *const p)
{
    if (!p->payload)
        return;
    CNvBitReader br(p->payload, p->len);
    if (p->start) {
        start = br.Read(8);
        if (start) {
            if ((++cc & 15) == p->cc)
                Append(p->payload + 1, p->len - 1);
            if (p->len < start + 1)
                return;
            br.Skip(start << 3);
        }
        pid = p->pid;
        struct {
            unsigned off;
            unsigned n;
        } h = {(br.Tell() >> 3) - 1, 0};
        if (p->len < h.off + 9)
            return;
        table_id = br.Read(8);
        if (table_id == 0xff)
            return;
        syntax = br.Read(1);
        br.Skip(3);
        length = br.Read(12);
        br.Skip(18);
        version = br.Read(5);
        current = br.Read(1);
        number = br.Read(8);
        last = br.Read(8);
        fill = 0;
        Append(p->payload + h.off + 1, p->len - h.off - 1);
        cc = p->cc;
    } else {
        if (((++cc & 15) == p->cc)) {
            cc &= 15;
            { register __typeof__(p) p_h __asm__("r5") = p;
            __asm__ volatile ("" : : "r" (p));
            Append(p_h->payload, p_h->len);
            }
        }
    }
}
