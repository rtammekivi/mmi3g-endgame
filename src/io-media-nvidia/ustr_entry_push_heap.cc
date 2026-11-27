/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct ustr {
    unsigned short *p;
    ustr(const ustr &o);
    ~ustr();
    ustr &operator=(const ustr &o) __asm__("FUN_080ba480");
    const unsigned short *c_str() const __asm__("FUN_080ba500");
};
int ue_cmp(const unsigned short *a, const unsigned short *b) __asm__("FUN_08180fc0");

struct ue_entry {
    ustr name;
    int flag;
};

struct ue_less {
    bool operator()(const ue_entry &a, const ue_entry &b) const
    {
        if (a.flag && !b.flag)
            return true;
        if (!a.flag && b.flag)
            return false;
        return ue_cmp(a.name.c_str(), b.name.c_str()) < 0;
    }
};

void ue_push_heap(ue_entry *first, int hole, int top, ue_entry value, ue_less comp) __asm__("FUN_081786a0");

void ue_push_heap(ue_entry *first, int hole, int top, ue_entry value, ue_less comp)
{
    int parent = (hole - 1) / 2;
    while (hole > top && comp(*(first + parent), value)) {
        *(first + hole) = *(first + parent);
        hole = parent;
        parent = (hole - 1) / 2;
    }
    *(first + hole) = value;
}
