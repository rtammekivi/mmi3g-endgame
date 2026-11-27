/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc _ZdaPv=0x08045984 */
struct hb_buf {
    int rd;
    int wr;
    unsigned char *data;
    int len;

    hb_buf(unsigned int n);
    ~hb_buf();
    int Reset() __asm__("FUN_08249fc0");
};

hb_buf::hb_buf(unsigned int n)
{
    rd = 0;
    wr = 0;
    len = 0;
    data = new unsigned char[n];
}

hb_buf::~hb_buf()
{
    if (data)
        delete[] data;
}

int hb_buf::Reset()
{
    rd = 0;
    wr = 0;
    len = 0;
    return 0;
}

__asm__(".set FUN_08249ec0, _ZN6hb_bufC2Ej");
__asm__(".set FUN_08249f00, _ZN6hb_bufC1Ej");
__asm__(".set FUN_08249f40, _ZN6hb_bufD2Ev");
__asm__(".set FUN_08249f80, _ZN6hb_bufD1Ev");
