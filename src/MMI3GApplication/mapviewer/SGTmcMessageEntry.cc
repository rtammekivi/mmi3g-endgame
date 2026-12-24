/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "CHBList.h"

class CGTmcRequest {
public:
    int m_data[1];
};

class CGTmcRequestList {
public:
    CGTmcRequestList &operator=(const CGTmcRequestList &other) __asm__("FUN_09350fb8");

private:
    int m_data[5];
};

struct SGTmcMessageRequests {
    SGTmcMessageRequests &operator=(const SGTmcMessageRequests &other)
    {
        if (this != &other) {
            m_requests = other.m_requests;
            m_state = other.m_state;
        }
        return *this;
    }

    CGTmcRequestList m_requests;
    int m_state;
};

struct SGTmcMessageKey {
    int m_data[3];
};

struct SGTmcMessageEntry {
    SGTmcMessageEntry &operator=(const SGTmcMessageEntry &other) __asm__("FUN_09350ff8");

    SGTmcMessageKey m_key;
    SGTmcMessageRequests m_requests;
};

SGTmcMessageEntry &SGTmcMessageEntry::operator=(const SGTmcMessageEntry &other)
{
    if (this != &other) {
        m_key = other.m_key;
        m_requests = other.m_requests;
    }
    return *this;
}
