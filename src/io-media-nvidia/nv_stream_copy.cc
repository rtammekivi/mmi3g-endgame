/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc _ZdaPv=0x08045984 */
class gz_Progress {
public:
    virtual void v0();
    virtual void v1();
    virtual void progress(long long pos);
};

class gz_Src {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual int read(long long n, char *buf, long long *got);
};

class gz_Dst {
public:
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
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual int write(long long n, char *buf, long long *put);
};

int gz_stream_copy(void *self, gz_Src *src, gz_Dst *dst, gz_Progress *prog) __asm__("FUN_08240500");
int gz_stream_copy(void *self, gz_Src *src, gz_Dst *dst, gz_Progress *prog)
{
    if (src == 0 || dst == 0)
        return 0x8000000a;
    if (prog)
        prog->progress(0);
    char *buf = new char[0x1000];
    long long total = 0;
    long long last = 0;
    bool done = false;
    do {
        long long got;
        src->read(0x1000, buf, &got);
        if (got != 0x1000)
            done = true;
        if (got != 0) {
            long long put;
            dst->write(got, buf, &put);
            if (prog) {
                total += got;
                if (total - last > 0x800000) {
                    prog->progress(total);
                    last = total;
                }
            }
        }
    } while (!done);
    if (buf)
        delete[] buf;
    if (prog)
        prog->progress(total);
    return 0;
}
