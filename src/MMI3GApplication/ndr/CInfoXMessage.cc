/* cflags: -gcc=3.4 -O3 -fno-regmove -fdelayed-branch -fno-strict-aliasing -falign-functions=2 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -fno-exceptions -fno-rtti -fno-inline-functions -fno-gcse -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: _ZTV13CInfoXMessage=0x0992e528 _ZN13CInfoXMessageC1Ev=0x08f514c0 _ZN13CInfoXMessageC1Eii=0x08f514e8 _ZN13CInfoXMessageC1EiiRK6CValue=0x08f51510 _ZN13CInfoXMessageC1ERKS_=0x08f51850 _ZN13CInfoXMessageD1Ev=0x08f51538 _ZN13CInfoXMessageD0Ev=0x08f51558 _ZN6CValueC1Ev=0x08f53860 _ZN6CValueC1ERKS_=0x08f52770 _ZN6CValueD1Ev=0x08f51b00 _ZdlPv=0x0807e414 */
#include "CInfoXMessage.h"

CInfoXOutput &operator<<(CInfoXOutput &stream, const int &value) __asm__("FUN_0806232e");
CInfoXOutput &operator<<(CInfoXOutput &stream, const unsigned &value) __asm__("FUN_0805e9f6");
CInfoXInput &operator>>(CInfoXInput &stream, int &value) __asm__("FUN_08062310");
CInfoXInput &operator>>(CInfoXInput &stream, unsigned &value) __asm__("FUN_0805e9d8");

CInfoXMessage::CInfoXMessage()
    : m_id(-1), m_type(-1), m_index(0)
{
}

CInfoXMessage::CInfoXMessage(int id, int type)
    : m_id(id), m_type(type), m_index(0)
{
}

CInfoXMessage::CInfoXMessage(int id, int type, const CValue &value)
    : m_id(id), m_type(type), m_index(0), m_value(value)
{
}

CInfoXMessage::~CInfoXMessage()
{
}

CInfoXMessage &CInfoXMessage::operator=(const CInfoXMessage &message)
{
    if (this != &message) {
        m_id = message.m_id;
        m_type = message.m_type;
        m_index = message.m_index;
        m_value = message.m_value;
    }
    return *this;
}

CInfoXMessage::CInfoXMessage(const CInfoXMessage &message)
    : m_id(-1), m_type(-1), m_index(0)
{
    CInfoXMessage::operator=(message);
}

CInfoXOutput &operator<<(CInfoXOutput &stream, const CValue &value)
{
    unsigned size = value.size();
    const void *data = value.data();
    stream.transfer(data, size);
    return stream;
}

CInfoXOutput &operator<<(CInfoXOutput &stream, const CInfoXMessage &message)
{
    stream << message.id();
    stream << message.type();
    stream << message.index();
    stream << message.value();
    return stream;
}

CInfoXInput &operator>>(CInfoXInput &stream, CValue &value)
{
    int type = 0;
    stream >> type;
    unsigned length = 0;
    stream >> length;
    value.resize(length);
    void *buffer = value.buffer();
    stream.transfer(buffer, length);
    CValueData *data = const_cast<CValueData *>(value.data());
    if (data) {
        data->m_type = type;
        data->m_length = length;
    }
    value.updateValue(length, value.buffer());
    return stream;
}

CInfoXInput &operator>>(CInfoXInput &stream, CInfoXMessage &message)
{
    int id = -1;
    stream >> id;
    message.setId(id);
    int type = -1;
    stream >> type;
    message.setType(type);
    unsigned index = 0;
    stream >> index;
    message.setIndex(index);
    stream >> message.value();
    return stream;
}
