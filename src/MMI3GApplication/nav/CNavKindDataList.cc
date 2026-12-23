/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CNavKindDataBaseC2Ev=0x08084be0 _ZN12CNavKindDataC1Ev=0x08e3d5c4 _ZN12CNavKindDataC1EiRK14CNavDataBuffer=0x08e3d600 _ZN12CNavKindDataD1Ev=0x08e3d684 _ZTV12CNavKindData=0x0986a028 _ZN14CNavDataBufferC1Ei=0x08defe44 _ZNK7CHBListI12CNavKindDataEixEi=0x08e3d27c _ZN7CHBListI12CNavKindDataEixEi=0x08e3d2e0 _ZN7CHBListI12CNavKindDataE6appendERKS0_=0x08e3d500 */
#include "CHBList.h"
#include "CNavDataBuffer.h"

int copyBuffer(CNavDataBuffer *target, const CNavDataBuffer &source) __asm__("FUN_08df096c");
void writeBuffer(CNavDataBuffer *target, const CNavDataBuffer &source, int hasSize) __asm__("FUN_08df07d4");

class CNavKindDataBase {
public:
    CNavKindDataBase();
};

class CNavKindData : public CNavKindDataBase {
public:
    CNavKindData();
    CNavKindData(int kind, const CNavDataBuffer &data);
    virtual ~CNavKindData();
    virtual bool v2();
    virtual bool read(CNavDataBuffer &buffer);
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e3d7ec");
    CNavKindData &operator=(const CNavKindData &other) __asm__("FUN_08e3d650");
    int kind() const __asm__("FUN_08e3d718");
    void setData(const CNavDataBuffer &data) { copyBuffer(&m_data, data); }

private:
    void init() {}

    unsigned char m_kind;
    CNavDataBuffer m_data;
};

extern template struct CHBList<CNavKindData>;

class CNavKindDataList {
public:
    virtual ~CNavKindDataList();
    const CNavKindData &at(int index) const __asm__("FUN_08e3d2b4");
    bool store(int kind, const CNavDataBuffer &data) __asm__("FUN_08e3d51c");

private:
    unsigned char m_kind;
    CHBList<CNavKindData> m_entries;
    CNavKindData m_default;
};

const CNavKindData &CNavKindDataList::at(int index) const
{
    if (index >= m_entries.count() || index < 0)
        return m_default;
    return m_entries[index];
}

bool CNavKindDataList::store(int kind, const CNavDataBuffer &data)
{
    m_kind = kind;
    int count = m_entries.count();
    for (int i = 0; i < count; i++) {
        if (m_entries[i].kind() == kind) {
            m_entries[i].setData(data);
            return true;
        }
    }
    CNavKindData entry(kind, data);
    m_entries.append(entry);
    return true;
}

CNavKindData::CNavKindData()
    : m_kind(0), m_data(64)
{
    init();
}

CNavKindData::CNavKindData(int kind, const CNavDataBuffer &data)
    : m_kind(kind), m_data(data.size())
{
    copyBuffer(&m_data, data);
}

CNavKindData &CNavKindData::operator=(const CNavKindData &other)
{
    if (this != &other) {
        m_kind = other.m_kind;
        copyBuffer(&m_data, other.m_data);
    }
    return *this;
}

bool CNavKindData::write(CNavDataBuffer &buffer) const
{
    buffer.writeByte(m_kind);
    writeBuffer(&buffer, m_data, 1);
    return true;
}
