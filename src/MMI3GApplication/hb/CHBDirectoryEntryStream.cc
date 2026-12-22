/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
class CHBOutputStream;

CHBOutputStream &operator<<(CHBOutputStream &stream, const int &value) __asm__("FUN_0805e9f6");

class CHBNameList {
public:
    CHBOutputStream &write(CHBOutputStream &stream) const __asm__("FUN_0806c720");

    int m_0[4];
};

struct CHBNamedValue {
    CHBNameList m_names;
    unsigned m_value;
};

CHBOutputStream &operator<<(CHBOutputStream &stream, const CHBNamedValue &entry) __asm__("FUN_0806c784");

CHBOutputStream &operator<<(CHBOutputStream &stream, const CHBNamedValue &entry)
{
    int value = entry.m_value;
    return entry.m_names.write(stream) << value;
}
