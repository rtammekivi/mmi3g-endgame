/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN9CHBSqlRowC1Ev=0x08f5b518 _ZN9CHBSqlRowD1Ev=0x08f5b550 _ZN12CHBSqlColumnC1Ev=0x08f5b138 _ZN7CHBListIxEC1Ev=0x08787ffc _ZN7CHBListIxED1Ev=0x08788060 _ZN7CHBListIxE6resizeEiRKx=0x087d1cac _ZN7CHBListIxE6appendERKx=0x08789b58 _ZN7CHBListIxEaSERKS0_=0x0887d848 _ZN7CHBListIxEixEi=0x08788888 _ZN7CHBListIxE6removeEii=0x087889a4 _ZN7CHBListIyE6resizeEiRKy=0x084075ac _ZN7CHBListIyE6appendERKy=0x083fb8d8 _ZN15CVCardImportJobC1EP22CVCardExchangePresCtrlRK9CHBString=0x088a8e90 */

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CVCardExchangePresCtrl.h"

extern const char selectHashcodesText[] __asm__("s_09690c44");

template <> CHBList<long long>::CHBList();
template <> CHBList<long long>::~CHBList();
template <> CHBList<long long> &CHBList<long long>::operator=(const CHBList<long long> &other);
template <> long long &CHBList<long long>::operator[](int i);
template <> void CHBList<long long>::resize(int n, const long long &fill);
template <> void CHBList<long long>::append(const long long &value);
template <> void CHBList<long long>::remove(int first, int last);
template <> void CHBList<unsigned long long>::resize(int n, const unsigned long long &fill);
template <> void CHBList<unsigned long long>::append(const unsigned long long &value);

int findId(const CHBList<long long> &ids, const long long &id) __asm__("FUN_0878801a");

class CVCardImportJob : public CHBJob {
public:
    CVCardImportJob(CVCardExchangePresCtrl *presCtrl, const CHBString &path);

private:
    int m_4[10];
};

bool CVCardExchangePresCtrl::readFileName(CHBDmsSqlView *view, CHBString &fileName)
{
    CHBSqlRow row;
    CHBSqlColumn column;
    const CHBSqlColumns *columns = view->columns();
    if (columns == 0)
        return false;
    if (columns->count() != 1)
        return false;
    if (view->status() != 1)
        return false;
    if (CHBSqlRowIndex(0) != view->fetchRow(0, &row))
        return false;
    fileName = row.value(0).toPlainString();
    return true;
}

bool CVCardExchangePresCtrl::readIds(CHBDmsSqlView *view, CHBList<long long> &ids)
{
    CHBSqlRow row;
    CHBSqlColumn column;
    ids.resize(0, 0);
    const CHBSqlColumns *columns = view->columns();
    if (columns == 0)
        return false;
    if (columns->count() != 1)
        return false;
    for (unsigned i = 0; i < (unsigned)view->status(); i++) {
        view->fetchRow(i, &row);
        ids.append(row.value(0).toInt64());
    }
    return true;
}

bool CVCardExchangePresCtrl::readHashcodes(CHBDmsSqlView *view, CHBList<unsigned long long> &hashcodes)
{
    CHBSqlRow row;
    CHBSqlColumn column;
    hashcodes.resize(0, 0);
    const CHBSqlColumns *columns = view->columns();
    if (columns == 0)
        return false;
    if (columns->count() != 1)
        return false;
    for (unsigned i = 0; i < (unsigned)view->status(); i++) {
        view->fetchRow(i, &row);
        hashcodes.append(row.value(0).toUInt64());
    }
    return true;
}

void CVCardExchangePresCtrl::invertSelection(unsigned count, CHBList<long long> &ids)
{
    CHBList<long long> unselected;
    for (unsigned i = 1; i <= count; i++)
        if (findId(ids, i) == -1)
            unselected.append(i);
    ids = unselected;
}

void CVCardExchangePresCtrl::importNextFile()
{
    if (m_importIds.count() == 0 || hasStatus(m_importStatus, STATUS_ADB_FULL)) {
        m_commandHandler->importEntriesFromVector(activeProfileStorage(), maxLocalEntries(), m_entries);
    } else {
        CHBVariant id;
        id = (unsigned)m_importIds[0];
        m_importIds.remove(0, 0);
        m_fileNameView = m_dms->createView(this, m_queries.valueAt(m_queries.find(m_source)), 0, -1, 0, 0, &id, -1);
    }
}

void CVCardExchangePresCtrl::importFileNameReceived()
{
    if (m_fileNameView->state() == 2 && m_fileNameView->status() == 1) {
        CHBString name;
        if (readFileName(m_fileNameView, name)) {
            CHBString path;
            joinPath(*m_mountPaths.valueAt(m_mountPaths.find(m_source)), name, path);
            m_importJob = m_thread.add(new CVCardImportJob(this, path));
        } else {
            m_importStatus |= 1 << STATUS_MEDIA_REMOVED;
            importNextFile();
        }
    } else {
        m_importStatus |= 1 << STATUS_MEDIA_REMOVED;
        importNextFile();
    }
}

void CVCardExchangePresCtrl::hashcodesReceived()
{
    readHashcodes(m_hashcodeView, m_hashcodes);
    importNextFile();
}

void CVCardExchangePresCtrl::importVCard(const int &source, const int &listMode, const CHBList<long long> &ids)
{
    m_importIds = ids;
    switch (source) {
    case VIEW_BLUETOOTH:
        m_commandHandler->moveFromBtInbox(ids, activeLocStorage());
        break;
    case VIEW_USB:
    case VIEW_SD_CARD_LEFT:
    case VIEW_SD_CARD_RIGHT:
        switch (listMode) {
        case LIST_MODE_ALL:
            m_importIds.resize(0, 0);
        case LIST_MODE_UNSELECTED:
            invertSelection(m_fileCounts.valueAt(m_queries.find(source)), m_importIds);
            break;
        }
        m_importTotal = m_importIds.count();
        m_importStatus = 0;
        m_source = source;
        m_hashcodeView = m_dms->createView(this, selectHashcodesText, 0, -1, 0, 0, 0, -1);
        break;
    default:
        responseImportVCardResult(2, 0, 0, 1 << STATUS_NOT_POSSIBLE);
        break;
    }
}
