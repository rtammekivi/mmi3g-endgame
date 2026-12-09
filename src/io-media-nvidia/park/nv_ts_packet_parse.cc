/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-cse-skip-blocks */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct CNvBitReader {
    CNvBitReader(const unsigned char *p, unsigned len);
    ~CNvBitReader();
    unsigned Read(int bits) __asm__("FUN_082318a0");
    char d[20];
};

__asm__(".set _ZN12CNvBitReaderC1EPKhj, FUN_08231840\n"
        ".set _ZN12CNvBitReaderD1Ev, FUN_08231880\n"
        ".global FUN_081a5a80\n.set FUN_081a5a80, _ZN18CNvTransportPacket5ParseEPKhj");

struct CNvTransportPacket {
    void clear()
    {
        error = 0;
        start = 0;
        priority = 0;
        pid = 0;
        scrambling = 0;
        afc = 0;
        cc = 0;
        af_len = 0;
        discontinuity = 0;
        random_access = 0;
        pcr = 0;
        len = 0;
        payload = 0;
    }
    int Parse(const unsigned char *buf, unsigned n);
    unsigned error;
    unsigned start;
    unsigned priority;
    unsigned pid;
    unsigned scrambling;
    unsigned afc;
    unsigned cc;
    unsigned af_len;
    unsigned discontinuity;
    unsigned random_access;
    unsigned long long pcr;
    unsigned len;
    const unsigned char *payload;
};

int CNvTransportPacket::Parse(const unsigned char * const buf, unsigned n)
{
    clear();
    CNvBitReader br(buf, n);
    if (br.Read(8) != 0x47) {
        pid = 0x1fff;
        return 0;
    }
    error = br.Read(1);
    start = br.Read(1);
    priority = br.Read(1);
    pid = br.Read(13);
    scrambling = br.Read(2);
    afc = br.Read(2);
    cc = br.Read(4);
    do {
        if (error == 1)
            break;
        if (start != 0 && pid == 0x1fff)
            break;
        if (afc != 1) {
            if (pid == 0x1fff)
                break;
            if (afc == 0)
                break;
        }
        if (scrambling != 0 && (pid <= 1 || pid == 0x1fff))
            break;
        len = 184;
        if (afc == 2 || afc == 3) {
            af_len = br.Read(8);
            __asm__ ("" : "+r" (af_len));
            __asm__ ("" : "+r" (af_len));
            if (af_len != 0) {
                discontinuity = br.Read(1);
                random_access = br.Read(1);
                br.Read(1);
                unsigned pcr_flag = br.Read(1);
                br.Read(1);
                br.Read(1);
                br.Read(1);
                br.Read(1);
                if (pcr_flag) {
                    unsigned long long base = br.Read(32);
                    base = (base << 1) | br.Read(1);
                    br.Read(6);
                    unsigned long long ext = (unsigned long long)br.Read(1) << 8;
                    ext |= br.Read(8);
                    pcr = base * 300 + ext;
                }
            }
            if (af_len <= 182)
                len = 183 - af_len;
            else
                len = 0;
        }
        if (afc == 1 || afc == 3) {
            payload = buf + 188 - len;
            if (__builtin_expect(len != 0, 1))
                return 1;
            break;
        }
        return 1;
    } while (0);
    return 0;
}
