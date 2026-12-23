/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08050474 _ZN13CHBNamedValueD1Ev=0x08058ddc _ZN13CHBNamedValueC1ERKS_=0x08058e28 _ZN18CHBNamedValueEntryC1ERKiRK13CHBNamedValue=0x08058e50 _ZN18CHBNamedValueEntryD1Ev=0x08058e10 _ZN18CHBNamedValueEntryC1Ev=0x08058e6c _ZN7CHBListI18CHBNamedValueEntryEC1Ev=0x08058e88 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

class CHBString {
public:
    CHBString(const CHBString &other);

private:
    char *m_text;
};

struct CHBNamedValue {
    CHBNamedValue(const CHBNamedValue &other);
    ~CHBNamedValue();

    CHBString m_name;
    int m_value;
};

CHBNamedValue::CHBNamedValue(const CHBNamedValue &other) : m_name(other.m_name), m_value(other.m_value)
{
}

struct CHBNamedValueEntry {
    CHBNamedValueEntry();
    CHBNamedValueEntry(const int &key, const CHBNamedValue &value);
    ~CHBNamedValueEntry();

    int m_key;
    CHBNamedValue m_value;
};

CHBNamedValueEntry::CHBNamedValueEntry(const int &key, const CHBNamedValue &value) : m_key(key), m_value(value)
{
}

CHBNamedValueEntry::~CHBNamedValueEntry()
{
}

template CHBList<CHBNamedValueEntry>::CHBList();
