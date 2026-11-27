/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct CNvTransportSectionFilter {
    char pad[0x1814];
    unsigned table_id;
};

struct CNvTransportParser;

typedef int (CNvTransportParser::*ft_ts_handler)(CNvTransportSectionFilter *f);

struct ft_ts_table {
    ft_ts_handler *p;
    ft_ts_handler operator[](unsigned i) { return p[i]; }
};

struct CNvTransportParser {
    virtual void key();
    virtual int OnSection(CNvTransportSectionFilter *f);
    virtual int GetDiscontinuity(int *disc, long long *t);
    virtual int GetTime(long long *t);
    virtual int ClearFlag();
    const unsigned char *FindSync(const unsigned char *p, unsigned *len);
    char pad4[32];
    long long t36;
    int x44;
    int pad48;
    long long t52;
    char pad60[32];
    ft_ts_table handlers;
    char pad96[0xe8 - 96];
    int x_e8;
};

const unsigned char *CNvTransportParser::FindSync(const unsigned char *p, unsigned *len)
{
    while (*len >= 188 && *p != 0x47) {
        ++p;
        --*len;
    }
    return p;
}

int CNvTransportParser::ClearFlag()
{
    x_e8 = 0;
    return 0;
}

int CNvTransportParser::GetTime(long long *t)
{
    *t = t36;
    return 0;
}

int CNvTransportParser::GetDiscontinuity(int *disc, long long *t)
{
    *disc = x44 != 0;
    *t = t52;
    return 0;
}

int CNvTransportParser::OnSection(CNvTransportSectionFilter *f)
{
    int r = (int)0x8000000a;

    if (f->table_id <= 0x1fff)
        r = (this->*handlers[f->table_id])(f);
    return r;
}

__asm__(".global FUN_081ac660\n.set FUN_081ac660, _ZN18CNvTransportParser8FindSyncEPKhPj\n"
        ".global FUN_081ac702\n.set FUN_081ac702, _ZN18CNvTransportParser9OnSectionEP25CNvTransportSectionFilter + 2");
