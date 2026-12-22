/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
class CHBStream;

CHBStream &writeHeader(CHBStream &stream, const void *message) __asm__("FUN_0808d37c");
CHBStream &operator<<(CHBStream &stream, const class CHBByteStream &data) __asm__("FUN_0807d92c");
CHBStream &operator<<(CHBStream &stream, const int &value) __asm__("FUN_0808ccba");
CHBStream &operator<<(CHBStream &stream, const short &value) __asm__("FUN_0808ccf6");

class CHBByteStream {
    int m_0[6];
};

struct CHBMostMessage {
    int m_0[3];
    CHBByteStream m_data;
    int m_sender;
    short m_receiver;
};

CHBStream &operator<<(CHBStream &stream, const CHBMostMessage &message) __asm__("FUN_0808cec0");

CHBStream &operator<<(CHBStream &stream, const CHBMostMessage &message)
{
    writeHeader(stream, &message);
    stream << message.m_data;
    stream << message.m_sender;
    stream << message.m_receiver;
    return stream;
}
