/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

class CHBMessageStream;

struct CHBPairList {
    int m_0[4];
};

CHBMessageStream &write(const CHBPairList &list, CHBMessageStream &stream) __asm__("FUN_0806c720");
CHBMessageStream &read(CHBPairList &list, CHBMessageStream &stream) __asm__("FUN_0806c67c");
CHBMessageStream &operator<<(CHBMessageStream &stream, const int &value) __asm__("FUN_0806232e");
CHBMessageStream &operator>>(CHBMessageStream &stream, int &value) __asm__("FUN_08062310");

inline CHBMessageStream &operator<<(CHBMessageStream &stream, const CHBPairList &list) { return write(list, stream); }
inline CHBMessageStream &operator>>(CHBMessageStream &stream, CHBPairList &list) { return read(list, stream); }

class CObjectAccessRowList {
public:
    CHBMessageStream &write(CHBMessageStream &stream) const __asm__("FUN_084c9e48");
    CHBMessageStream &read(CHBMessageStream &stream) __asm__("FUN_084ca390");

private:
    void resize(int count) __asm__("FUN_084ca2c4");

    int m_count;
    int m_capacity;
    CHBPairList *m_data;
    CHBPairList m_default;
};

CHBMessageStream &CObjectAccessRowList::write(CHBMessageStream &stream) const
{
    int count = m_count;
    stream << count << m_default;
    for (int i = 0; i < m_count; i++)
        stream << m_data[i];
    return stream;
}

CHBMessageStream &CObjectAccessRowList::read(CHBMessageStream &stream)
{
    int count = 0;
    stream >> count >> m_default;
    resize(count);
    for (int i = 0; i < count; i++)
        stream >> m_data[i];
    m_count = count;
    return stream;
}
