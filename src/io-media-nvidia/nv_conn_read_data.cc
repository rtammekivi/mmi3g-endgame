/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
class CNvNetFile {
public:
    int ReadData(long long size, unsigned char *buf, long long &read);
    int ValidateConnectionAndFileHandle();
    int Read(unsigned char *buf, unsigned int &n);
    char x0[48];
    long long m_pos;
};

int CNvNetFile_Validate(CNvNetFile *) __asm__("FUN_08248c60");
int CNvNetFile_Read(CNvNetFile *, unsigned char *, unsigned int &) __asm__("FUN_082482c0");
inline int CNvNetFile::ValidateConnectionAndFileHandle() { return CNvNetFile_Validate(this); }
inline int CNvNetFile::Read(unsigned char *buf, unsigned int &n) { return CNvNetFile_Read(this, buf, n); }

static inline bool hf_failed(int r) { return r < 0; }

extern "C" int FUN_08248040(CNvNetFile *, long long, unsigned char *, long long &)
    __attribute__((alias("_ZN10CNvNetFile8ReadDataExPhRx")));

int CNvNetFile::ReadData(long long size, unsigned char *buf, long long &read)
{
    read = 0;
    int hr = ValidateConnectionAndFileHandle();
    bool f = hf_failed(hr);
    if (f)
        return hr;
    unsigned int n = size;
    hr = Read(buf, n);
    m_pos += n;
    read = n;
    return hr;
}
