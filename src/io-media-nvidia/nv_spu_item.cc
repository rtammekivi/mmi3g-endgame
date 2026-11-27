/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc _ZdaPv=0x08045984 strlen=0x08045d20 strcpy=0x08044fb8 */
extern "C" unsigned strlen(const char *s);
extern "C" char *strcpy(char *d, const char *s);

class gf_item {
public:
    gf_item();
    gf_item(int t, int v);
    gf_item(const gf_item &o);
    gf_item &operator=(const gf_item &o);
    ~gf_item();

    int type;
    char pad4[136 - 4];
    char *name;
    int val;
};

gf_item::gf_item()
{
    type = 66;
    val = 0;
    name = 0;
}

gf_item::gf_item(int t, int v)
{
    type = t;
    val = v;
    name = 0;
}

gf_item::gf_item(const gf_item &o)
{
    *this = o;
}

gf_item &gf_item::operator=(const gf_item &o)
{
    __builtin_memcpy(this, &o, sizeof(*this));
    if (o.name) {
        name = new char[strlen(o.name) + 1];
        strcpy(name, o.name);
    }
    return *this;
}

gf_item::~gf_item()
{
    if (name)
        delete[] name;
}

extern "C" void FUN_081f1e40(void) __attribute__((alias("_ZN7gf_itemC1Ev")));
extern "C" void FUN_081f1ee0(void) __attribute__((alias("_ZN7gf_itemaSERKS_")));
extern "C" void FUN_081f1fa0(void) __attribute__((alias("_ZN7gf_itemD1Ev")));
