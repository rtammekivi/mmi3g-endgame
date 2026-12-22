/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CHBLogdevStreamC1Ei=0x08defe44 _ZN15CHBLogdevStreamD1Ev=0x08defea8 */

class CHBLogdevStream {
public:
    CHBLogdevStream(int size = 32);
    ~CHBLogdevStream();
    const char *data() const __asm__("FUN_0807d964");
    int size() const __asm__("FUN_081b0284");

private:
    int m_0[9];
};

class CNavSegmentList {
public:
    int serialize(CHBLogdevStream &stream) const __asm__("FUN_081b05d4");
};

class CHBOutputStream {
public:
    virtual ~CHBOutputStream();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual CHBOutputStream &write(const char *data, int size);
};

CHBOutputStream &operator<<(CHBOutputStream &stream, const CNavSegmentList &segments) __asm__("FUN_081b0660");

CHBOutputStream &operator<<(CHBOutputStream &stream, const CNavSegmentList &segments)
{
    CHBLogdevStream buffer;
    segments.serialize(buffer);
    const char *data = buffer.data();
    int size = buffer.size();
    stream.write(data, size);
    return stream;
}
