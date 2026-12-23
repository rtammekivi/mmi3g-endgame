/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */

void hbLog(int channel, int level, const char *format, ...) __asm__("FUN_08059664");

struct CHBTraceVersion {
    unsigned short majorNumber() const { return m_major; }
    unsigned short minorNumber() const { return m_minor; }
    unsigned short patchNumber() const { return m_patch; }

    unsigned short m_major;
    unsigned short m_minor;
    unsigned short m_patch;
};

class CHBTraceLink {
public:
    virtual ~CHBTraceLink();
    virtual void disconnect();
    virtual int connect();
};

class CHBTracer {
public:
    void setName(const char *name) __asm__("FUN_08051230");
    int isCompatible(const CHBTraceVersion &required) __asm__("FUN_080512ac");
    void connect(const char *name) __asm__("FUN_08051304");

    char *m_name;
    int m_process;
    CHBTraceLink *volatile m_link;
    CHBTraceVersion m_version;
};

extern const CHBTraceVersion requiredVersion __asm__("d_08080630");
extern const char sVersionMismatch[] __asm__("s_08076cb4");

void CHBTracer::connect(const char *name)
{
    setName(name);
    if (isCompatible(requiredVersion)) {
        CHBTraceLink *link = m_link;
        if (link)
            link->connect();
    } else if (m_link) {
        hbLog(0, 2, sVersionMismatch, m_version.majorNumber(), m_version.minorNumber(), m_version.patchNumber(),
              requiredVersion.majorNumber(), requiredVersion.minorNumber(), requiredVersion.patchNumber());
    }
}
