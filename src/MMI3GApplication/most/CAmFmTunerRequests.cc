/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBLogFuncPropArrayOfRecord.h"
#include "CHBLogFuncPropSingle.h"

class CAmFmTunerPropertyc05 : public CHBLogFuncPropSingle {
public:
    CAmFmTunerPropertyc05();
    virtual ~CAmFmTunerPropertyc05();
    int requestValue() __asm__("FUN_084e308c");
};

class CAmFmTunerPropertye01 : public CHBLogFuncPropArrayOfRecord {
public:
    CAmFmTunerPropertye01();
    virtual ~CAmFmTunerPropertye01();
    enum { COLUMNS = 7 };
    int requestAll() __asm__("FUN_084e70f4");

private:
    void request(int record, int column)
    {
        if (!m_getMask.isSet(record * m_recordWidth + column))
            m_getMask.set(record * m_recordWidth + column);
    }
};

int CAmFmTunerPropertyc05::requestValue()
{
    int changed = 0;
    if (!m_getMask.isSet(0)) {
        m_getMask.set(0);
        changed = 1;
    }
    return changed;
}

int CAmFmTunerPropertye01::requestAll()
{
    for (int record = 0; record < m_maxRecords; record++) {
        if (record <= 1)
            createRecords(record + 1);
        if (record < m_recordCount) {
            request(record, 0);
            request(record, 1);
            request(record, 2);
            request(record, 3);
            request(record, 4);
            request(record, 5);
            request(record, 6);
        }
    }
    return 1;
}
