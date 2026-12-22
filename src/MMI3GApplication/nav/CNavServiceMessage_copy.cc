/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CNavServiceMessageC1ERKS_=0x08e49ff4 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZTV18CNavServiceMessage=0x0986c688 */
#include "CHBString.h"

class CHBMessageStream {
public:
    CHBMessageStream(const CHBMessageStream &other);
    ~CHBMessageStream();

private:
    int m_0[6];
};

class CNavServiceMessage {
public:
    CNavServiceMessage(const CNavServiceMessage &other);
    virtual ~CNavServiceMessage();

private:
    int m_id;
    unsigned short m_kind;
    CHBString m_name;
    int m_state;
    CHBMessageStream m_data;
    int m_size;
};

CNavServiceMessage::CNavServiceMessage(const CNavServiceMessage &other)
    : m_id(other.m_id), m_kind(other.m_kind), m_name(other.m_name), m_state(other.m_state), m_data(other.m_data), m_size(other.m_size)
{
}
