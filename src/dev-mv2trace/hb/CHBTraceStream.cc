/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-regmove */

class CHBStreamBase {
public:
    CHBStreamBase();
    virtual ~CHBStreamBase();
};

class CHBStreamBuffer {
public:
    virtual ~CHBStreamBuffer();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual int write(const void *data, unsigned size);

    int m_4;
    int m_8;
    int m_size;
    int m_16;
};

class CHBTraceStream : public CHBStreamBase, public CHBStreamBuffer {
public:
    void writeLong(int value) __asm__("FUN_08049b54");
};

void CHBTraceStream::writeLong(int value)
{
    char c = value;
    write(&c, 1);
    c = value >> 8;
    write(&c, 1);
    unsigned short high = value >> 16;
    c = high;
    write(&c, 1);
    c = high >> 8;
    write(&c, 1);
}
