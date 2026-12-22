/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBLogFuncPropArrayOfRecord.h"

class CMostConnectionsStatusList : public CHBLogFuncPropArrayOfRecord {
public:
    CMostConnectionsStatusList();
    int requestAll() __asm__("FUN_08ff8770");

private:
    void requestField(int record, int column)
    {
        if (!m_getMask.isSet(record * m_recordWidth + column))
            m_getMask.set(record * m_recordWidth + column);
    }
};

int CMostConnectionsStatusList::requestAll()
{
    for (int record = 0; record < m_maxRecords; record++) {
        if (record <= 1)
            createRecords(record + 1);
        if (record < m_recordCount) {
            requestField(record, 0);
            requestField(record, 1);
            requestField(record, 2);
            requestField(record, 3);
        }
    }
    return 1;
}
