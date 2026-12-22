/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
extern const char s_linkFile[] __asm__("s_094271a4");

void assertFailed(int level, const char *file, int line) __asm__("FUN_08e8ba78");

inline int isOptionSet(unsigned int options, int option)
{
    return (options >> option) & 1;
}

class CScoutWayOptions {
public:
    void setOptions(unsigned int options) __asm__("FUN_0823cc64");

private:
    int m_state;
    int m_values[22];
    unsigned int m_isEnabled : 1;
    unsigned int m_usesLinks : 1;
    unsigned int m_usesNodes : 1;
    unsigned int m_usesNames : 1;
    unsigned int m_usesSigns : 1;
    unsigned int m_usesTimes : 1;
    unsigned int m_isLimited : 1;
    unsigned int m_usesTolls : 1;
    unsigned int m_usesFerries : 1;
    unsigned int m_usesTunnels : 1;
    unsigned int m_usesTrains : 1;
    unsigned int m_usesHighways : 1;
};

void CScoutWayOptions::setOptions(unsigned int options)
{
    if (m_state != 2)
        assertFailed(0, s_linkFile, 416);
    if (!isOptionSet(options, 0))
        m_isEnabled = 0;
    if (isOptionSet(options, 1))
        m_usesLinks = 1;
    if (isOptionSet(options, 2))
        m_usesNodes = 1;
    if (isOptionSet(options, 3))
        m_usesNames = 1;
    if (isOptionSet(options, 4))
        m_usesSigns = 1;
    if (isOptionSet(options, 5))
        m_usesTimes = 1;
    if (!isOptionSet(options, 6))
        m_isLimited = 0;
    if (isOptionSet(options, 7))
        m_usesTolls = 1;
    if (isOptionSet(options, 8))
        m_usesFerries = 1;
    if (isOptionSet(options, 9))
        m_usesTunnels = 1;
    if (isOptionSet(options, 10))
        m_usesTrains = 1;
    if (isOptionSet(options, 11))
        m_usesHighways = 1;
}
