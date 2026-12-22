/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CScoutOptionC1EiP17IScoutOptionValue10ScoutLimit=0x0823a8c0 */
#include "CNavTrace.h"

extern const char s_option[] __asm__("s_094270c4");

class IScoutOptionValue {
public:
    virtual void parse(const char *text);
    virtual void setDefault();
    virtual void setMinimum();
    virtual void setMaximum();
    virtual const char *getText();
};

struct ScoutLimit {
    int m_minimum;
    int m_maximum;
};

class CScoutOption {
public:
    CScoutOption(int id, IScoutOptionValue *value, ScoutLimit limit);

private:
    int m_id;
    IScoutOptionValue *m_value;
    ScoutLimit m_limit;
};

CScoutOption::CScoutOption(int id, IScoutOptionValue *value, ScoutLimit limit)
    : m_id(id), m_value(value), m_limit(limit)
{
    if (value)
        navTrace(scoutOptionTrace, s_option, value->getText(), id);
}
