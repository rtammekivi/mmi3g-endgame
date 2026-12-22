/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CGCallInformationC1Ev=0x08f7de78 _ZTV17CGCallInformation=0x099366d8 _ZN9CHBStringD1Ev=0x08077774 _ZNK7CHBListI17CGCallInformationEixEi=0x0841008c _ZN7CHBListI17CGCallInformationE6removeEii=0x08f7e680 */
#pragma interface "CGCallInformation.cc"
#include "CHBString.h"

struct CGPhoneStates {
    bool operator==(const CGPhoneStates &other) const __asm__("FUN_08f7dc4c");

    int m_activation;
    int m_phone;
};

struct CGPhoneLockStates {
    bool operator==(const CGPhoneLockStates &other) const __asm__("FUN_08f7dc78");

    int m_activation;
    int m_power;
    int m_phone;
    int m_lock;
};

struct CGNetworkStates {
    bool operator==(const CGNetworkStates &other) const __asm__("FUN_08f7dcb4");

    int m_registration;
    int m_technology;
    int m_field;
    CHBString m_provider;
    short m_country;
    int m_network;
};

struct CGSignalStates {
    bool operator==(const CGSignalStates &other) const __asm__("FUN_08f7de00");

    int m_quality;
    int m_registration;
    unsigned short m_level;
};

class CValueStream;

CValueStream &operator>>(CValueStream &stream, CHBString &value) __asm__("FUN_0807809c");
CValueStream &operator>>(CValueStream &stream, int &value) __asm__("FUN_08062310");
CValueStream &operator>>(CValueStream &stream, signed char &value) __asm__("FUN_080ee4b4");
CValueStream &operator>>(CValueStream &stream, unsigned char &value) __asm__("FUN_0805e960");

enum CallDirection {
    IncomingCall,
    OutgoingCall,
};

CValueStream &operator>>(CValueStream &stream, CallDirection &value) __asm__("FUN_08f7de3c");

class CGCallInformation {
public:
    CGCallInformation();
    virtual ~CGCallInformation();
    CGCallInformation &operator=(const CGCallInformation &other) __asm__("FUN_08f7df60");
    bool operator==(const CGCallInformation &other) const __asm__("FUN_08f7dfb4");
    bool operator!=(const CGCallInformation &other) const __asm__("FUN_08f7e020");
    friend CValueStream &operator>>(CValueStream &stream, CGCallInformation &call) __asm__("FUN_08f7e134");
    const CHBString &id() const { return m_id; }

private:
    CHBString m_id;
    CHBString m_number;
    int m_index;
    int m_multiParty;
    CallDirection m_direction;
    unsigned char m_state;
};

CValueStream &operator>>(CValueStream &stream, CGCallInformation &call) __asm__("FUN_08f7e134");

bool CGPhoneStates::operator==(const CGPhoneStates &other) const
{
    bool equal = false;
    if (this != &other) {
        if (m_activation == other.m_activation && m_phone == other.m_phone)
            equal = true;
    } else {
        equal = true;
    }
    return equal;
}

bool CGPhoneLockStates::operator==(const CGPhoneLockStates &other) const
{
    bool equal = false;
    if (this != &other) {
        if (m_activation == other.m_activation && m_phone == other.m_phone && m_power == other.m_power
            && m_lock == other.m_lock)
            equal = true;
    } else {
        equal = true;
    }
    return equal;
}

bool CGNetworkStates::operator==(const CGNetworkStates &other) const
{
    bool equal = false;
    if (this != &other) {
        if (m_registration == other.m_registration && m_technology == other.m_technology && m_field == other.m_field
            && m_provider == other.m_provider && m_country == other.m_country && m_network == other.m_network)
            equal = true;
    } else {
        equal = true;
    }
    return equal;
}

bool CGSignalStates::operator==(const CGSignalStates &other) const
{
    bool equal = false;
    if (this != &other) {
        if (m_registration == other.m_registration && m_level == other.m_level && m_quality == other.m_quality)
            equal = true;
    } else {
        equal = true;
    }
    return equal;
}

CGCallInformation::CGCallInformation()
    : m_index(-1), m_multiParty(0), m_direction(IncomingCall), m_state(255)
{
}

CGCallInformation &CGCallInformation::operator=(const CGCallInformation &other)
{
    if (this != &other) {
        m_id = other.m_id;
        m_number = other.m_number;
        m_index = other.m_index;
        m_multiParty = other.m_multiParty;
        m_direction = other.m_direction;
        m_state = other.m_state;
    }
    return *this;
}

bool CGCallInformation::operator==(const CGCallInformation &other) const
{
    if (m_id == other.m_id && m_number == other.m_number && m_index == other.m_index
        && m_multiParty == other.m_multiParty && m_direction == other.m_direction && m_state == other.m_state)
        return true;
    return false;
}

bool CGCallInformation::operator!=(const CGCallInformation &other) const
{
    if (m_id != other.m_id || m_number != other.m_number || m_index != other.m_index
        || m_multiParty != other.m_multiParty || m_direction != other.m_direction || m_state != other.m_state)
        return true;
    return false;
}

CValueStream &operator>>(CValueStream &stream, CGCallInformation &call)
{
    signed char multiParty;
    stream >> call.m_id;
    stream >> call.m_number;
    stream >> call.m_index;
    stream >> multiParty;
    call.m_multiParty = multiParty != 0;
    stream >> call.m_direction;
    stream >> call.m_state;
    return stream;
}

template <class T>
class CHBList {
public:
    const T &operator[](int index) const;
    void remove(int first, int last);

    int count() const { return m_count; }

private:
    int m_count;
    T *m_data;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char callInformationListSource[] __asm__("s_09936750");

class CGCallInformationList {
public:
    int indexOf(const CHBString &id) const __asm__("FUN_08f7e58c");
    int remove(int index) __asm__("FUN_08f7e6f8");

private:
    int m_revision;
    CHBList<CGCallInformation> m_calls;
};

int CGCallInformationList::indexOf(const CHBString &id) const
{
    int found = -1;
    int count = m_calls.count();
    for (int i = 0; i < count; i++) {
        if (m_calls[i].id() == id) {
            found = i;
            break;
        }
    }
    return found;
}

int CGCallInformationList::remove(int index)
{
    int removed = 0;
    if (index < 0) {
        hbAssertFailed(199, callInformationListSource);
    } else if (m_calls.count() <= index) {
        hbAssertFailed(199, callInformationListSource);
    } else {
        m_calls.remove(index, index);
        removed = 1;
    }
    return removed;
}
