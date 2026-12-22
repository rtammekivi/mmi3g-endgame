/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CByteListC1Ev=0x0835cd10 _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 */

class CByteList {
public:
    CByteList();
    CByteList(const CByteList &list);
    unsigned char &operator[](int index) __asm__("FUN_0832be04");
    void append(const unsigned char &value) __asm__("FUN_0832bf24");
    int size() const { return m_0; }

private:
    int m_0;
    int m_4[3];
};

struct CMediaKeyTail;

class CHBInputStream {
public:
    void get(int &value) __asm__("FUN_0805e9d8");
};

int readInt(void *stream, int &value) __asm__("FUN_0805e9d8");
int writeInt(void *stream, const int &value) __asm__("FUN_0805e9f6");

struct CMediaKey {
    int m_0;
    int m_4;
    int m_8;
};

int readTail(void *stream, int &value) __asm__("FUN_08c7cc7c");
int writeTail(void *stream, const int &value) __asm__("FUN_08c7cc9c");

struct CHBSink {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int write(const void *data, unsigned size);
    int m_4[2];
};

class CHBMemoryStream {
public:
    CHBMemoryStream();
    ~CHBMemoryStream();
    const unsigned char *data() const __asm__("FUN_0807d964");

    int m_0;
    CHBSink m_4;
    unsigned m_16;
    int m_20;
};

void decodeKey(CMediaKey *key, CByteList &list) __asm__("FUN_0876d348");
CByteList encodeKey(const CMediaKey *key) __asm__("FUN_0876d3d8");

static inline void put(CHBSink *sink, unsigned char value)
{
    sink->write(&value, 1);
}

void decodeKey(CMediaKey *key, CByteList &list)
{
    CHBMemoryStream stream;
    for (int i = 0; i < list.size(); i++)
        put(&stream.m_4, list[i]);
    readInt(&stream, key->m_0);
    readInt(&stream, key->m_4);
    readTail(&stream, key->m_8);
}

CByteList encodeKey(const CMediaKey *key)
{
    CByteList list;
    CHBMemoryStream stream;
    CHBSink *sink = &stream.m_4;
    writeInt(sink, key->m_0);
    writeInt(sink, key->m_4);
    writeTail(sink, key->m_8);
    const unsigned char *data = stream.data();
    if (data) {
        for (unsigned i = 0; i < stream.m_16; i++) {
            unsigned char value = data[i];
            list.append(value);
        }
    }
    return list;
}
