/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
struct CWayAttributes {
    char m_header[130];
    short m_attributes[11];
    int m_values[14];
};

class CWayAttributeFlags {
public:
    void clear() __asm__("FUN_08225228");
    void set(int flag) __asm__("FUN_0822523a");
    int getFlags() __asm__("FUN_0822524e");

private:
    int m_flags;
};

class CWayElement;

class CWay {
public:
    const CWayElement *getElement() __asm__("FUN_082289e4");
};

class CWayTarget {
public:
    void setFlags(int flags) __asm__("FUN_0822407a");
};

int readAttributes(const CWayElement *element, CWayAttributes *attributes) __asm__("FUN_08ecd8e0");

class CWayAttributeReader {
public:
    void update(CWayTarget *target, CWay *way) __asm__("FUN_08225408");
};

void CWayAttributeReader::update(CWayTarget *target, CWay *way)
{
    CWayAttributes attributes;
    if (!readAttributes(way->getElement(), &attributes)) {
        CWayAttributeFlags flags;
        flags.clear();
        if (attributes.m_attributes[0])
            flags.set(4096);
        if (attributes.m_attributes[1])
            flags.set(16384);
        if (attributes.m_attributes[2])
            flags.set(128);
        if (attributes.m_attributes[3])
            flags.set(2048);
        if (attributes.m_attributes[4])
            flags.set(8);
        if (attributes.m_attributes[5])
            flags.set(8192);
        if (attributes.m_attributes[8])
            flags.set(1024);
        if (attributes.m_attributes[10])
            flags.set(64);
        if (attributes.m_attributes[6])
            flags.set(32);
        if (attributes.m_attributes[7])
            flags.set(16);
        target->setFlags(flags.getFlags());
    }
}
