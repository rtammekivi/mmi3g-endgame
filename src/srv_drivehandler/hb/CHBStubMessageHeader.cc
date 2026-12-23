/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
#pragma interface
void *hbFill(void *to, int value, unsigned size) __asm__("FUN_0804306c");

class CInterfaceVersion {
public:
    CInterfaceVersion(int major, int minor, int revision);
    CInterfaceVersion(const CInterfaceVersion &other);

private:
    int m_0[3];
};

class CHBInputStream {
public:
    virtual ~CHBInputStream();
    virtual int hasData(int timeout);
    virtual void vf12();
    virtual void vf16();
    virtual int read(void *data, unsigned size);
};

class CHBOutputStream {
public:
    virtual ~CHBOutputStream();
    virtual void vf8();
    virtual void vf12();
    virtual void vf16();
    virtual int write(const void *data, unsigned size);
};

struct CHBVersionNumbers {
    unsigned short m_major;
    unsigned short m_minor;
    unsigned short m_revision;
};

class CHBStubMessage {
public:
    enum { Response = 0x200, RequestError, Attribute, AttributeError, RequestRejected };

    bool isType(int type) const { return m_type == type; }
    void readHeader(CHBInputStream &stream) __asm__("FUN_08071058");
    CHBOutputStream &writeAddress(CHBOutputStream &stream, int withAddress) const __asm__("FUN_0804c1ac");
    void setInterfaceVersion(const CHBVersionNumbers &version) __asm__("FUN_080711d8");
    CHBOutputStream &write(CHBOutputStream &stream, int withAddress) const __asm__("FUN_08071290");
    CInterfaceVersion interfaceVersion() const __asm__("FUN_08071200");

private:
    int m_0[7];
    int m_28;
    int m_type;
    int m_id;
    int m_client;
    int m_error;
    CHBVersionNumbers m_version;
};

void CHBStubMessage::readHeader(CHBInputStream &stream)
{
    hbFill(&m_28, 0, 16);
    hbFill(&m_version, 0, 8);
    stream.read(&m_28, 16);
    if (isType(RequestError) || isType(AttributeError) || isType(RequestRejected))
        stream.read(&m_error, 4);
    else
        m_error = 0x7fffffff;
    if (m_id == -2 && m_type == Attribute)
        stream.read(&m_version, 8);
}

void CHBStubMessage::setInterfaceVersion(const CHBVersionNumbers &version)
{
    unsigned short *numbers = &m_version.m_major;
    numbers[0] = version.m_major;
    numbers[1] = version.m_minor;
    numbers[2] = version.m_revision;
}

CHBOutputStream &CHBStubMessage::write(CHBOutputStream &stream, int withAddress) const
{
    if (withAddress)
        writeAddress(stream, withAddress);
    stream.write(&m_28, 16);
    if (isType(RequestError) || isType(AttributeError) || isType(RequestRejected))
        stream.write(&m_error, 4);
    if (m_id == -2 && m_type == Attribute)
        stream.write(&m_version, 8);
    return stream;
}
