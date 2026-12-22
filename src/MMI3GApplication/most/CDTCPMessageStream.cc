/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CHBMemoryStreamC1Ei=0x0807dc60 _ZN15CHBMemoryStreamD1Ev=0x0807d524 */

struct CHBSink {
    int m_0;
};

int writeByte(CHBSink *sink, const unsigned char &value) __asm__("FUN_0805e97e");
int readByte(void *stream, unsigned char &value) __asm__("FUN_0805e960");

class CHBMemoryStream {
public:
    CHBMemoryStream(int size);
    CHBMemoryStream(const CHBMemoryStream &stream);
    ~CHBMemoryStream();

    int m_0;
    CHBSink m_4;
    int m_8[2];
    unsigned m_16;
    int m_20;
};

struct CDTCPMessage {
    int size() const { return (unsigned char)m_14; }

    char m_0[14];
    unsigned short m_14;
    unsigned char m_16[240];
};

CHBMemoryStream openMessage(const CDTCPMessage &message) __asm__("FUN_0873cae4");
void unpackMessage(int unused, const CDTCPMessage &message, unsigned char *kind, CHBMemoryStream *data)
    __asm__("FUN_0873d48c");

CHBMemoryStream openMessage(const CDTCPMessage &message)
{
    CHBMemoryStream stream(message.size());
    for (unsigned short i = 0; i < (unsigned)message.size(); i++)
        writeByte(&stream.m_4, message.m_16[i]);
    return stream;
}

void unpackMessage(int unused, const CDTCPMessage &message, unsigned char *kind, CHBMemoryStream *data)
{
    CHBMemoryStream stream = openMessage(message);
    CHBMemoryStream &rest = stream;
    readByte(&stream, *kind);
    for (unsigned i = 0; i < rest.m_16 - 1; i++) {
        unsigned char value;
        readByte(&rest, value);
        writeByte(&data->m_4, value);
    }
}
