/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -DCHBSTRING_INLINE_COMPARE_ASSIGN -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 strcmp=0x0804bcd4 _ZN17CGStoppedTimeInfoC1EPKcS1_S1_it=0x0935af6c _ZN17CGStoppedTimeInfoC1EPKcS1_S1_i=0x0935b014 _ZN17CGStoppedTimeInfoD1Ev=0x0935b0a4 _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#include "CGMapPerformanceCheck.h"

unsigned short hbThreadId() __asm__("FUN_08083014");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_CGMapPerformanceCheck_cpp[] __asm__("s_09a160f0");

inline const char *textOf(const CHBString &string)
{
    return *reinterpret_cast<const char *const *>(&string);
}

inline bool isEqual(const CHBString &a, const CHBString &b)
{
    if (a.length() != b.length())
        return false;
    if (textOf(a) == textOf(b))
        return true;
    return strcmp(a.c_str(), b.c_str()) == 0;
}

inline int isDifferent(const CHBString &a, const CHBString &b)
{
    if (a.length() != b.length())
        return true;
    if (strcmp(a.c_str(), b.c_str()))
        return true;
    return false;
}

CGStoppedTimeInfo *CGMapPerformanceCheck::find(const char *name) const
{
    CGStoppedTimeInfo *info = m_first;
    while (info) {
        if (isEqual(info->name(), name))
            break;
        info = info->next();
    }
    if (info) {
        for (CGStoppedTimeInfo *other = info->next(); other; other = other->next()) {
            const int isSame = 1 ^ isDifferent(other->name(), name);
            if (isSame)
                hbAssertFailed(100, s_CGMapPerformanceCheck_cpp);
        }
    }
    return info;
}

void CGMapPerformanceCheck::clear()
{
    CGStoppedTimeInfo *info = m_first;
    while (info) {
        CGStoppedTimeInfo *const current = info;
        info = info->next();
        delete current;
    }
    m_first = 0;
}

CGStoppedTimeInfo *CGMapPerformanceCheck::find(const CGStoppedTimeInfo &info) const
{
    CGStoppedTimeInfo *current = m_first;
    while (current) {
        if (current->isSame(info))
            return current;
        current = current->next();
    }
    return current;
}

CGStoppedTimeInfo *CGMapPerformanceCheck::start(const char *name, const char *file, const char *test, int line,
                                                int isAnyThread)
{
    CGStoppedTimeInfo *info;
    const unsigned short threadId = hbThreadId();
    if (isAnyThread)
        info = find(CGStoppedTimeInfo(name, file, test, line));
    else
        info = find(CGStoppedTimeInfo(name, file, test, line, threadId));
    if (!info) {
        if (isAnyThread)
            info = new CGStoppedTimeInfo(name, file, test, line);
        else
            info = new CGStoppedTimeInfo(name, file, test, line, threadId);
        if (!m_first) {
            m_last = info;
            m_first = info;
        } else if (m_last) {
            m_last->setNext(info);
            m_last = info;
        }
        info->start();
    } else {
        info->start();
    }
    return info;
}
