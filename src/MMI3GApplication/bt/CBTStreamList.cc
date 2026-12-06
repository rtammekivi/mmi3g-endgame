/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBStream {
public:
    CHBStream &operator<<(const int &v) __asm__("FUN_0806232e");
    CHBStream &operator<<(const short &v) __asm__("FUN_0847a7ec");
};

struct CBTShortList {
    int m_count;
    int m_capacity;
    short *m_data;
    short m_default;
};

CHBStream &writeShortList(const CBTShortList &l, CHBStream &s) __asm__("FUN_0847f140");
CHBStream &writeShortList(const CBTShortList &l, CHBStream &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}
