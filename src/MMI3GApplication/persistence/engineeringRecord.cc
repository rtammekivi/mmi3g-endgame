/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "CPersistencePresCtrl.h"

struct SEngineeringRecord {
    SEngineeringRecord &operator=(const SEngineeringRecord &other) __asm__("FUN_08928138");

    long long m_key;
    long long m_id;
    int m_value;
    CHBString m_name;
    CHBString m_text;
    int m_state;
};

SEngineeringRecord &SEngineeringRecord::operator=(const SEngineeringRecord &other)
{
    m_key = other.m_key;
    m_id = other.m_id;
    m_value = other.m_value;
    m_name = other.m_name;
    m_text = other.m_text;
    m_state = other.m_state;
    return *this;
}
