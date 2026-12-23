/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
class CHBValueStream;

CHBValueStream &operator<<(CHBValueStream &stream, const unsigned char &value) __asm__("FUN_080ee4d2");
CHBValueStream &operator>>(CHBValueStream &stream, unsigned char &value) __asm__("FUN_080ee4b4");

class CTMCStationInfo {
public:
    enum { NAME_SIZE = 8 };

    CHBValueStream &store(CHBValueStream &stream) const __asm__("FUN_08e4a218");
    CHBValueStream &load(CHBValueStream &stream) __asm__("FUN_08e4a27c");

private:
    unsigned char m_0;
    unsigned char m_1;
    unsigned char m_2;
    unsigned char m_3;
    unsigned char m_4;
    unsigned char m_name[NAME_SIZE];
};

CHBValueStream &CTMCStationInfo::store(CHBValueStream &stream) const
{
    stream << m_0;
    stream << m_1;
    stream << m_2;
    stream << m_3;
    stream << m_4;
    for (int i = 0; i < NAME_SIZE; i++)
        stream << m_name[i];
    return stream;
}

CHBValueStream &CTMCStationInfo::load(CHBValueStream &stream)
{
    stream >> m_0;
    stream >> m_1;
    stream >> m_2;
    stream >> m_3;
    stream >> m_4;
    for (int i = 0; i < NAME_SIZE; i++)
        stream >> m_name[i];
    return stream;
}
