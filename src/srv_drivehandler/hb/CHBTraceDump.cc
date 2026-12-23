/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "CHBString.h"

class CHBOutputStream {
public:
    virtual ~CHBOutputStream();
    virtual void vf8();
    virtual void vf12();
    virtual void vf16();
    virtual int write(const void *data, unsigned size);
};

CHBOutputStream &operator<<(CHBOutputStream &stream, const unsigned &value) __asm__("FUN_08047ce2");

class CHBMemoryStream {
public:
    const char *data() const __asm__("FUN_080543f4");
    unsigned size() const { return m_written; }

private:
    int m_0[4];
    unsigned m_written;
    unsigned m_read;
};

struct CHBTraceReply {
    int m_type;
    CHBMemoryStream m_payload;
};

CHBOutputStream &operator<<(CHBOutputStream &stream, const CHBTraceReply &reply) __asm__("FUN_08050c70");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CHBTraceReply &reply)
{
    stream.write(&reply, 4);
    const CHBMemoryStream &payload = reply.m_payload;
    unsigned size = payload.size();
    stream << size;
    const char *data = payload.data();
    stream.write(data, size);
    return stream;
}
