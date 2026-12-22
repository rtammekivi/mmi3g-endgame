/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CGMmeRipRequestC1EiRK9CHBStringyy=0x083e81a4 _ZN15CGMmeRipRequestC1EiRK9CHBStringS2_yy=0x083e821c _ZN15CGMmeRipRequestC1ERK9CHBStringi=0x083e82bc _ZN15CGMmeRipRequestC1EiRK9CHBStringiyy=0x083e8304 _ZN15CGMmeRipRequestC1Ei=0x083e8354 _ZTV15CGMmeRipRequest=0x094fef9c _ZN9CHBStringC1ERKS_=0x08078b38 */
#include "CGMmeRipRequest.h"

CGMmeRipRequest::CGMmeRipRequest(int type, const CHBString &name, unsigned long long id, unsigned long long option)
    : m_type(type), m_name(name), m_mode(0), m_deleteMode(0)
{
    m_id = id;
    m_option = option;
}

CGMmeRipRequest::CGMmeRipRequest(int type, const CHBString &name, const CHBString &value, unsigned long long id,
                                 unsigned long long option)
    : m_type(type), m_name(name), m_value(value), m_mode(0), m_deleteMode(0)
{
    m_id = id;
    m_option = option;
}

CGMmeRipRequest::CGMmeRipRequest(const CHBString &files, int startMode)
    : m_type(RIPREQUESTTYPE_RIP_MULTIPLE), m_name(files), m_mode(0), m_deleteMode(0)
{
    m_id = 0;
    m_startMode = startMode;
}

CGMmeRipRequest::CGMmeRipRequest(int type, const CHBString &name, int mode, unsigned long long id,
                                 unsigned long long option)
    : m_type(type), m_name(name), m_mode(mode), m_deleteMode(0)
{
    m_id = id;
    m_option = option;
}

CGMmeRipRequest::CGMmeRipRequest(int ripMode) : m_type(RIPREQUESTTYPE_SET_RIPMODE), m_mode(0), m_deleteMode(0)
{
    m_ripMode = ripMode;
    m_option = 0;
}
