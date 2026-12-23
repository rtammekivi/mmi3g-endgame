/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char maneuverElementFile[] __asm__("s_0986986c");

#pragma interface

class CNavRGManeuverElement {
public:
    virtual ~CNavRGManeuverElement();
    CNavRGManeuverElement &operator=(const CNavRGManeuverElement &other)
    {
        m_type = other.m_type;
        m_direction = other.m_direction;
        m_level = other.m_level;
        return *this;
    }

private:
    int m_type;
    unsigned char m_direction;
    unsigned char m_level;
};

void copyManeuverElements(CNavRGManeuverElement *target, const CNavRGManeuverElement *source, int count) __asm__("FUN_08e37f98");

inline int isMissing(const void *target, const void *source)
{
    return (target == 0) | (source == 0);
}

void copyManeuverElements(CNavRGManeuverElement *target, const CNavRGManeuverElement *source, int count)
{
    if (isMissing(target, source) || count < 0)
        hbAssertFailed(51, maneuverElementFile);
    else {
        while (count-- > 0)
            target[count] = source[count];
    }
}
