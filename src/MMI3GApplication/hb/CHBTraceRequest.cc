/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CHBTraceRequestC1ER14CHBInputStream=0x0807b634 _ZN15CHBMemoryStreamC1Ej=0x0807dc60 _ZN15CHBMemoryStreamD1Ev=0x0807d524 */
#pragma interface

class CHBInputStream {
public:
    virtual ~CHBInputStream();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int read(void *data, int size);
};

class CHBOutputStream {
public:
    virtual ~CHBOutputStream();
};

class CHBMemoryStream : public CHBInputStream, public CHBOutputStream {
public:
    CHBMemoryStream(unsigned capacity);
    ~CHBMemoryStream();
    void append(CHBInputStream &stream, unsigned size) __asm__("FUN_0807db64");
    unsigned size() const { return m_written; }

private:
    int m_8[2];
    unsigned m_written;
    int m_read;
};

class CHBTraceRequest {
public:
    CHBTraceRequest(CHBInputStream &stream);

private:
    void reset()
    {
        int none = 0;
        m_type = none;
        m_length = none;
    }

    char m_type;
    unsigned m_length;
    int m_8;
    CHBMemoryStream m_payload;
};

CHBTraceRequest::CHBTraceRequest(CHBInputStream &stream) : m_type(0), m_length(0), m_8(0), m_payload(0)
{
    if (stream.read(&m_type, 1) == 1 && stream.read(&m_length, 4) == 4) {
        if (m_type != 9)
            return;
        unsigned received = 0;
        do {
            m_payload.append(stream, m_length - m_payload.size());
            received = m_payload.size() - received;
        } while (received != 0 && m_length > m_payload.size());
        if (!(m_length > m_payload.size()))
            return;
    }
    reset();
}
