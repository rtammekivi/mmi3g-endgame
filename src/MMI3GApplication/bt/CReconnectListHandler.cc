/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _Znaj=0x0807e760 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN17CReconnectElementC1Ev=0x08809d7c _ZN7CHBListI17CReconnectElementEC1Ev=0x0880f6a8 _ZN7CHBListI17CReconnectElementED1Ev=0x0880f79c _ZN7CHBListI17CReconnectElementEixEi=0x0880f930 _ZNK7CHBListI17CReconnectElementEixEi=0x0880fe00 _ZN7CHBListI17CReconnectElementE6removeEii=0x08810390 _Z10hbListCopyI17CReconnectElementEvPT_PKS1_i=0x08810878 _ZN7CHBListI17CReconnectElementE7reserveEi=0x088108f4 _ZN7CHBListI17CReconnectElementE6resizeEiRKS0_=0x088109c0 _ZN7CHBListI17CReconnectElementE5clearEv=0x08810a44 _ZN7CHBListI17CReconnectElementE6insertEiiPKS0_=0x08810c40 _ZN7CHBListI17CReconnectElementE6appendERKS0_=0x08810da8 _ZN7CHBListI25CBTConnectionHistoryEntryEC1Ev=0x0847fc84 _ZN7CHBListI25CBTConnectionHistoryEntryEixEi=0x0880fc38 _ZN7CHBListI15CBTPairedDeviceEC1Ev=0x087f5a18 _ZN7CHBListI15CBTPairedDeviceEixEi=0x087f87b4 _ZTV21CReconnectListHandler=0x09650c4c _ZN21CReconnectListHandlerC1Ev=0x0880f8b4 */
#include "CHBTrace.h"
#include "CBluetoothPresCtrl.h"

enum {
    RECONNECT_STAGE_HIGH_PRIO1 = 0,
    RECONNECT_STAGE_HIGH_PRIO2 = 1,
    RECONNECT_STAGE_3_X_31 = 2,
    RECONNECT_STAGE_32_LOOP = 3,
    RECONNECT_STAGE_31_LOOP = 4
};
enum { RECONNECT_CATEGORY_1 = 0, RECONNECT_CATEGORY_2 = 1, RECONNECT_CATEGORY_3_1 = 2, RECONNECT_CATEGORY_3_2 = 3 };
enum {
    ST_UNSPECIFIED = 1,
    ST_TELEPHONY_HFP = 2,
    ST_TELEPHONY_SIMAP = 4,
    ST_TELEPHONY_HEADSET = 8,
    ST_TELEPHONY_HANDSET = 0x10,
    ST_AUDIO_SOURCE = 0x400,
    ST_SPP = 0x20000
};
enum { RECONNECT_COUNT = 3 };
enum { UUID_HEADSET = 0x1108 };

extern const CHBTraceInfo traceLogReconnectLists __asm__("d_09cfc258");
extern const CHBTraceInfo traceReconnectListsRemove __asm__("d_09cfc24c");
extern const CHBTraceInfo traceReconnectListsRestore __asm__("d_09cfc240");
extern const CHBTraceInfo traceRemoveFromReconnectLists __asm__("d_09cfc234");
extern const CHBTraceInfo traceDeleteElement __asm__("d_09cfc228");
extern const CHBTraceInfo traceDeleteReconnectTasks __asm__("d_09cfc21c");
extern const CHBTraceInfo traceDeleteAllReconnectTasks __asm__("d_09cfc210");
extern const CHBTraceInfo traceFetchReconnectingServices __asm__("d_09cfc204");
extern const CHBTraceInfo traceGetLRUHeadset __asm__("d_09cfc1f8");
extern const CHBTraceInfo traceGetNextValidElement __asm__("d_09cfc1ec");
extern const CHBTraceInfo traceGetNextListElement __asm__("d_09cfc1e0");
extern const CHBTraceInfo traceNextReconnectStage __asm__("d_09cfc1d4");
extern const CHBTraceInfo traceAddReconnectTask __asm__("d_09cfc1c8");
extern const CHBTraceInfo traceRemoveUntrustedDevices __asm__("d_09cfc1bc");
extern const CHBTraceInfo traceLogAll __asm__("d_09cfc1b0");

extern const char *reconnectStageNames[] __asm__("d_09a3ba50");
extern const char *reconnectCategoryNames[] __asm__("d_09a3ba64");
extern const CEnumName serviceTypeNames[] __asm__("d_09651ce4");
extern const char sourceFileListHandler[] __asm__("s_0965140c");
extern const char msgStageUnexpected[] __asm__("s_09650ef0");
extern const char msgStageChanged[] __asm__("s_09650f40");
extern const char msgFetchServices[] __asm__("s_09650fb4");
extern const char msgLogList1[] __asm__("s_09651018");
extern const char msgLogElement[] __asm__("s_09651064");
extern const char msgLogList2[] __asm__("s_0965109c");
extern const char msgLogList31[] __asm__("s_096510e8");
extern const char msgLogList32[] __asm__("s_09651134");
extern const char msgLogStage[] __asm__("s_09651180");
extern const char msgLogCurrentList[] __asm__("s_096511b4");
extern const char msgLogCounter[] __asm__("s_096511e8");
extern const char msgNextIndex[] __asm__("s_096512ec");
extern const char msgNextElement[] __asm__("s_09651328");
extern const char strTrue[] __asm__("s_09651360");
extern const char strFalse[] __asm__("s_09651368");
extern const char msgValidElement[] __asm__("s_09651370");
extern const char msgDeleteElement[] __asm__("s_096513cc");
extern const char msgDeleteAll[] __asm__("s_09651428");
extern const char msgRemoveFrom[] __asm__("s_0965147c");
extern const char msgRemoveUnspecified[] __asm__("s_096514b8");
extern const char strEmpty[] __asm__("d_09651218");
extern const char msgLRUIsHeadset[] __asm__("s_0965121c");
extern const char msgLRUNotTrusted[] __asm__("s_09651254");
extern const char strNo[] __asm__("s_09651294");
extern const char strMoreThanOne[] __asm__("s_09651298");
extern const char strOnlyThis[] __asm__("s_096512a8");
extern const char msgLRUFound[] __asm__("s_096512b4");
struct CServiceUuid {
    int service;
    unsigned short uuid;
};

extern const CServiceUuid serviceUuids[] __asm__("d_09651dac");
extern const char msgRestoreBroken[] __asm__("s_096517fc");
extern const char msgRestoreExtra[] __asm__("s_096517a0");
extern const char msgRestoreHistory[] __asm__("s_09651754");
extern const char msgRestoreLooking[] __asm__("s_096516d0");
extern const char strBthsPrefix[] __asm__("s_0965162c");
extern const char strNotTrusted[] __asm__("s_09651740");
extern const char strTrusted[] __asm__("s_09651738");
extern const char strUnknown[] __asm__("s_09651730");

static inline int bit4(unsigned m) { unsigned b = m >> 4; return b & 1; }
static inline unsigned uuidOf(const CBTProfileId &p) { return p.uuid; }

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileListHandler);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template <> CHBList<CReconnectElement>::CHBList();
template <> CHBList<CBTConnectionHistoryEntry>::CHBList();
template <> CHBList<CBTPairedDevice>::CHBList();
template <> void CHBList<CReconnectElement>::append(const CReconnectElement &value);

void CReconnectListHandler::nextReconnectStage()
{
    CHBTrace trace(&traceNextReconnectStage);
    if (mReconnectStage <= RECONNECT_STAGE_HIGH_PRIO2) {
        mReconnectStage = RECONNECT_STAGE_3_X_31;
        mCounter = RECONNECT_COUNT;
    } else if (mReconnectStage == RECONNECT_STAGE_3_X_31) {
        mCounter = 1;
        mReconnectStage = RECONNECT_STAGE_32_LOOP;
    } else if (mReconnectStage == RECONNECT_STAGE_32_LOOP) {
        mCounter = 1;
        mReconnectStage = RECONNECT_STAGE_31_LOOP;
    } else if (mReconnectStage == RECONNECT_STAGE_31_LOOP) {
        mReconnectStage = RECONNECT_STAGE_32_LOOP;
        mCounter = 1;
    } else {
        trace.error(msgStageUnexpected);
    }
    trace.info(msgStageChanged, reconnectStageNames[mReconnectStage], reconnectCategoryNames[mCurrentList], mCounter);
}

template CHBList<CReconnectElement>::~CHBList();

CReconnectListHandler::CReconnectListHandler()
    : mCounter(RECONNECT_COUNT), mCurrentList(RECONNECT_CATEGORY_1), mReconnectStage(RECONNECT_STAGE_HIGH_PRIO1),
      mIndex1(0), mIndex2(0), mIndex31(0), mIndex32(0)
{
}

template CReconnectElement &CHBList<CReconnectElement>::operator[](int i);

int CReconnectListHandler::fetchReconnectingServices()
{
    unsigned services = 0;
    CHBTrace trace(&traceFetchReconnectingServices);
    for (int i = 0; i < mList2.count(); i++)
        services |= mList2[i].service;
    for (int i = 0; i < mList31.count(); i++)
        services |= mList31[i].service;
    for (int i = 0; i < mList32.count(); i++)
        services |= mList32[i].service;
    trace.info(msgFetchServices, services);
    return services;
}

void CReconnectListHandler::logReconnectLists()
{
    CHBTrace trace(&traceLogReconnectLists);
    trace.info(msgLogList1, mList1.count());
    for (int i = 0; i < mList1.count(); i++)
        trace.info(msgLogElement, mList1[i].address.c_str(), enumName(serviceTypeNames, mList1[i].service));
    trace.info(msgLogList2, mList2.count());
    for (int i = 0; i < mList2.count(); i++)
        trace.info(msgLogElement, mList2[i].address.c_str(), enumName(serviceTypeNames, mList2[i].service));
    trace.info(msgLogList31, mList31.count());
    for (int i = 0; i < mList31.count(); i++)
        trace.info(msgLogElement, mList31[i].address.c_str(), enumName(serviceTypeNames, mList31[i].service));
    trace.info(msgLogList32, mList32.count());
    for (int i = 0; i < mList32.count(); i++)
        trace.info(msgLogElement, mList32[i].address.c_str(), enumName(serviceTypeNames, mList32[i].service));
}

void CReconnectListHandler::logAll()
{
    CHBTrace trace(&traceLogAll);
    trace.info(msgLogStage, reconnectStageNames[mReconnectStage]);
    trace.info(msgLogCurrentList, reconnectCategoryNames[mCurrentList]);
    trace.info(msgLogCounter, mCounter);
    logReconnectLists();
}

template CBTConnectionHistoryEntry &CHBList<CBTConnectionHistoryEntry>::operator[](int i);

int CReconnectListHandler::getLRUHeadset(CHBString &address)
{
    CHBTrace trace(&traceGetLRUHeadset);
    int moreThanOne = 0;
    address = strEmpty;
    for (int i = mHistory.count() - 1; i >= 0; i--) {
        if (mHistory[i].profile.uuid == UUID_HEADSET) {
            trace.info(msgLRUIsHeadset, mHistory[i].device.getAddress().c_str());
            CHBString headset = mHistory[i].device.getAddress();
            bool trusted = false;
            for (int j = 0; j < mTrustedDevices.count(); j++) {
                if (headset == mTrustedDevices[j].address) {
                    trusted = true;
                    break;
                }
            }
            if (trusted) {
                if (address == CHBString(strEmpty))
                    address = headset;
                else
                    moreThanOne = 1;
            } else {
                trace.info(msgLRUNotTrusted);
            }
        }
    }
    trace.info(msgLRUFound, address == CHBString(strEmpty) ? strNo : moreThanOne ? strMoreThanOne : strOnlyThis);
    return moreThanOne;
}

template const CReconnectElement &CHBList<CReconnectElement>::operator[](int i) const;

bool CReconnectListHandler::getNextListElement(const CReconnectElementList &list, int &index,
                                              CReconnectElement &element, int &listEnd)
{
    bool found = false;
    CHBTrace trace(&traceGetNextListElement);
    if (index < 0 || index >= list.count())
        index = 0;
    if (index < list.count()) {
        found = true;
        element = list[index];
        trace.info(msgNextIndex, index);
        index++;
        trace.info(msgNextElement, element.address.c_str(), enumName(serviceTypeNames, element.service));
    }
    if (index >= list.count())
        listEnd = 1;
    return found;
}

bool CReconnectListHandler::getNextElement31Loop(CReconnectElement &element)
{
    bool found = false;
    int listEnd = 0;
    if (mReconnectStage == RECONNECT_STAGE_31_LOOP) {
        if (mCounter != 0) {
            switch (mCurrentList) {
            case RECONNECT_CATEGORY_1:
                found = getNextListElement(mList1, mIndex1, element, listEnd);
                mCurrentList = RECONNECT_CATEGORY_2;
                break;
            case RECONNECT_CATEGORY_2:
                found = getNextListElement(mList2, mIndex2, element, listEnd);
                mCurrentList = RECONNECT_CATEGORY_3_1;
                break;
            case RECONNECT_CATEGORY_3_1:
                found = getNextListElement(mList31, mIndex31, element, listEnd);
                if (listEnd)
                    mCounter--;
                mCurrentList = RECONNECT_CATEGORY_1;
                break;
            default:
                return found;
            }
        } else {
            nextReconnectStage();
        }
    }
    return found;
}

bool CReconnectListHandler::getNextElement32Loop(CReconnectElement &element)
{
    bool found = false;
    int listEnd = 0;
    if (mReconnectStage == RECONNECT_STAGE_32_LOOP) {
        if (mCounter != 0) {
            switch (mCurrentList) {
            case RECONNECT_CATEGORY_1:
                found = getNextListElement(mList1, mIndex1, element, listEnd);
                mCurrentList = RECONNECT_CATEGORY_2;
                break;
            case RECONNECT_CATEGORY_2:
                found = getNextListElement(mList2, mIndex2, element, listEnd);
                mCurrentList = RECONNECT_CATEGORY_3_2;
                break;
            case RECONNECT_CATEGORY_3_2:
                found = getNextListElement(mList32, mIndex32, element, listEnd);
                if (listEnd)
                    mCounter--;
                mCurrentList = RECONNECT_CATEGORY_1;
                break;
            default:
                return found;
            }
        } else {
            nextReconnectStage();
        }
    }
    return found;
}

bool CReconnectListHandler::getNextElement3X31(CReconnectElement &element)
{
    bool found = false;
    int listEnd = 0;
    if (mCounter != 0) {
        switch (mCurrentList) {
        case RECONNECT_CATEGORY_1:
            found = getNextListElement(mList1, mIndex1, element, listEnd);
            mCurrentList = RECONNECT_CATEGORY_2;
            break;
        case RECONNECT_CATEGORY_2:
            found = getNextListElement(mList2, mIndex2, element, listEnd);
            mCurrentList = RECONNECT_CATEGORY_3_1;
            break;
        case RECONNECT_CATEGORY_3_1:
            found = getNextListElement(mList31, mIndex31, element, listEnd);
            if (listEnd)
                mCounter--;
            mCurrentList = RECONNECT_CATEGORY_1;
            break;
        default:
            return found;
        }
    } else {
        nextReconnectStage();
    }
    return found;
}

bool CReconnectListHandler::getNextElementHighPrio(CReconnectElement &element)
{
    bool found = false;
    int listEnd = 0;
    if (mReconnectStage <= RECONNECT_STAGE_HIGH_PRIO2) {
        if (mCounter != 0) {
            switch (mCurrentList) {
            case RECONNECT_CATEGORY_1:
                found = getNextListElement(mList1, mIndex1, element, listEnd);
                mCurrentList = RECONNECT_CATEGORY_2;
                break;
            case RECONNECT_CATEGORY_2:
                found = getNextListElement(mList2, mIndex2, element, listEnd);
                if (listEnd)
                    mCurrentList = RECONNECT_CATEGORY_3_1;
                else
                    mCurrentList = RECONNECT_CATEGORY_1;
                break;
            case RECONNECT_CATEGORY_3_1:
                if (mList31.count() > 0) {
                    element = mList31[0];
                    found = true;
                }
                mCurrentList = RECONNECT_CATEGORY_1;
                mReconnectStage = RECONNECT_STAGE_HIGH_PRIO2;
                mCounter--;
                break;
            default:
                return found;
            }
        } else {
            nextReconnectStage();
        }
    }
    return found;
}

bool CReconnectListHandler::getNextValidElement(CReconnectElement &element)
{
    bool found = false;
    CHBTrace trace(&traceGetNextValidElement);
    unsigned oldStage = mReconnectStage;
    int oldList = mCurrentList;
    int oldCounter = mCounter;
    while (mReconnectStage <= RECONNECT_STAGE_HIGH_PRIO2 && !found)
        found = getNextElementHighPrio(element);
    while (mReconnectStage == RECONNECT_STAGE_3_X_31 && !found)
        found = getNextElement3X31(element);
    while (mReconnectStage == RECONNECT_STAGE_31_LOOP && !found)
        found = getNextElement31Loop(element);
    while (mReconnectStage == RECONNECT_STAGE_32_LOOP && !found)
        found = getNextElement32Loop(element);
    while (mReconnectStage == RECONNECT_STAGE_31_LOOP && !found)
        found = getNextElement31Loop(element);
    do {
        trace.info(msgValidElement, reconnectStageNames[oldStage], reconnectStageNames[mReconnectStage],
                   reconnectCategoryNames[oldList], reconnectCategoryNames[mCurrentList], oldCounter, mCounter,
                   found ? strTrue : strFalse);
    } while (0);
    return found;
}

template void CHBList<CReconnectElement>::remove(int first, int last);

void CReconnectListHandler::deleteElement(const CHBString &address, const unsigned &services,
                                          CReconnectElementList &list, int &index)
{
    CHBTrace trace(&traceDeleteElement);
    for (int i = 0; i < list.count(); i++) {
        if (list[i].address == address && (list[i].service & services)) {
            trace.info(msgDeleteElement, list[i].address.c_str(), enumName(serviceTypeNames, list[i].service));
            list.remove(i, i);
            if (index > i)
                index--;
            deleteElement(address, services, list, index);
            break;
        }
    }
}

void CReconnectListHandler::deleteElement(const CHBString &address, const int &services)
{
    CHBTrace trace(&traceDeleteReconnectTasks);
    deleteElement(address, services, mList1, mIndex1);
    deleteElement(address, services, mList2, mIndex2);
    deleteElement(address, services, mList31, mIndex31);
    deleteElement(address, services, mList32, mIndex32);
}

void CReconnectListHandler::removeUntrustedDevices(CReconnectElementList &list, int &index)
{
    for (int i = 0; i < list.count(); i++) {
        bool trusted = false;
        for (int j = 0; j < mTrustedDevices.count(); j++) {
            if (list[i].address == mTrustedDevices[j].address) {
                trusted = true;
                break;
            }
        }
        if (!trusted) {
            const CHBString &address = list[i].address;
            int service = list[i].service;
            deleteElement(address, service, list, index);
            i = -1;
        }
    }
}

void CReconnectListHandler::removeUntrustedDevices()
{
    CHBTrace trace(&traceRemoveUntrustedDevices);
    removeUntrustedDevices(mList1, mIndex1);
    removeUntrustedDevices(mList2, mIndex2);
    removeUntrustedDevices(mList31, mIndex31);
    removeUntrustedDevices(mList32, mIndex32);
    logReconnectLists();
}

void CReconnectListHandler::reconnectListsRemove(int mask)
{
    CHBTrace trace(&traceReconnectListsRemove);
    for (int i = mList1.count() - 1; i >= 0; i--)
        if (mask & mList1[i].service) {
            const CHBString &address = mList1[i].address;
            int service = mList1[i].service;
            deleteElement(address, service, mList1, mIndex1);
        }
    for (int i = mList2.count() - 1; i >= 0; i--)
        if (mask & mList2[i].service) {
            const CHBString &address = mList2[i].address;
            int service = mList2[i].service;
            deleteElement(address, service, mList2, mIndex2);
        }
    for (int i = mList31.count() - 1; i >= 0; i--)
        if (mask & mList31[i].service) {
            const CHBString &address = mList31[i].address;
            int service = mList31[i].service;
            deleteElement(address, service, mList31, mIndex31);
        }
    for (int i = mList32.count() - 1; i >= 0; i--)
        if (mask & mList32[i].service) {
            const CHBString &address = mList32[i].address;
            int service = mList32[i].service;
            deleteElement(address, service, mList32, mIndex32);
        }
    logReconnectLists();
}

template void hbListCopy<CReconnectElement>(CReconnectElement *dst, const CReconnectElement *src, int n);
template void CHBList<CReconnectElement>::reserve(int n);
template void CHBList<CReconnectElement>::resize(int n, const CReconnectElement &fill);
template void CHBList<CReconnectElement>::clear();

void CReconnectListHandler::deleteAllReconnectTasks()
{
    CHBTrace trace(&traceDeleteAllReconnectTasks);
    trace.info(msgDeleteAll);
    mList1.clear();
    mList2.clear();
    mList31.clear();
    mList32.clear();
    mCurrentList = RECONNECT_CATEGORY_1;
    mCounter = RECONNECT_COUNT;
    mReconnectStage = RECONNECT_STAGE_HIGH_PRIO1;
    mIndex1 = 0;
    mIndex2 = 0;
    mIndex31 = 0;
    mIndex32 = 0;
}

void CReconnectListHandler::removeFromReconnectLists(const CHBString &address, const int &service)
{
    CHBTrace trace(&traceRemoveFromReconnectLists);
    trace.info(msgRemoveFrom, enumName(serviceTypeNames, service), address.c_str());
    switch (service) {
    case ST_AUDIO_SOURCE:
        mList1.clear();
        mIndex1 = 0;
        break;
    case ST_TELEPHONY_HANDSET:
    case ST_SPP:
        deleteElement(address, ST_TELEPHONY_HANDSET | ST_SPP, mList2, mIndex2);
        break;
    case ST_TELEPHONY_HEADSET:
        deleteElement(address, service, mList2, mIndex2);
        break;
    case ST_TELEPHONY_HFP:
    case ST_TELEPHONY_SIMAP:
        mList31.clear();
        mIndex31 = 0;
        mList32.clear();
        mIndex32 = 0;
        break;
    default:
        trace.info(msgRemoveUnspecified);
        break;
    }
    logReconnectLists();
}

extern const char msgAddAdding[] __asm__("s_09651688");
extern const char msgAddAlready[] __asm__("s_096515d8");
extern const char msgAddNotReconnectable[] __asm__("s_09651574");
extern const char msgAddNotTrusted[] __asm__("s_09651504");
extern const char msgAddSkipSimap[] __asm__("s_09651630");
extern const char strList1[] __asm__("s_0965154c");
extern const char strList2[] __asm__("s_09651554");
extern const char strList31[] __asm__("s_0965155c");
extern const char strList32[] __asm__("s_09651568");

static inline int isNotService(int s, int v) { return s != v; }

void CReconnectListHandler::addReconnectTask(const CHBString &address, const int &service)
{
    CHBTrace trace(&traceAddReconnectTask);
    CHBString listName;
    int i;
    bool trusted = false;
    for (i = 0; i < mTrustedDevices.count(); i++) {
        if (address == mTrustedDevices[i].address) {
            trusted = true;
            break;
        }
    }
    if (!trusted) {
        trace.error(msgAddNotTrusted, address.c_str(), enumName(serviceTypeNames, service));
    } else {
        CReconnectElementList *list;
        switch (service) {
        case ST_AUDIO_SOURCE:
            list = &mList1;
            listName = strList1;
            break;
        case ST_TELEPHONY_HEADSET:
        case ST_TELEPHONY_HANDSET:
        case ST_SPP:
            list = &mList2;
            listName = strList2;
            break;
        case ST_TELEPHONY_HFP:
        case ST_TELEPHONY_SIMAP:
            if (mList31.count() < 5) {
                list = &mList31;
                listName = strList31;
            } else {
                list = &mList32;
                listName = strList32;
            }
            break;
        default:
            trace.info(msgAddNotReconnectable, address.c_str(), enumName(serviceTypeNames, service));
            return;
        }
        int count = list->count();
        bool present = false;
        for (int j = 0; j < count; j++) {
            if ((*list)[j].address == address
                && ((*list)[j].service == service || (isNotService(service, ST_SPP) & isNotService(service, ST_TELEPHONY_HANDSET)))) {
                present = true;
                break;
            }
        }
        if (!present && list == &mList32) {
            for (int j = 0; j < mList31.count(); j++) {
                if (mList31[j].address == address) {
                    listName = strList31;
                    present = true;
                    break;
                }
            }
        }
        if (present) {
            trace.info(msgAddAlready, address.c_str(), enumName(serviceTypeNames, service), listName.c_str());
        } else {
            int skip = mTrustedDevices[i].m_8.mid(3) == CHBString(strBthsPrefix) && service == ST_TELEPHONY_SIMAP;
            bool add = true;
            if (skip) {
                trace.info(msgAddSkipSimap, address.c_str());
                add = false;
            }
            if (add) {
                CReconnectElement element;
                element.address = address;
                element.service = service;
                trace.info(msgAddAdding, listName.c_str(), element.address.c_str(), enumName(serviceTypeNames, element.service));
                list->append(element);
            }
        }
    }
}

void CReconnectListHandler::reconnectListsRestore(int mask)
{
    CHBTrace trace(&traceReconnectListsRestore);
    trace.info(msgRestoreLooking, mask);
    int j;
    for (int i = mHistory.count() - 1; i >= 0; i--) {
        CHBString address = mHistory[i].device.getAddress();
        bool trusted = false;
        const CBTProfileId &prof = mHistory[i].profile;
        const CServiceUuid *entry = serviceUuids;
        while (entry->service != ST_UNSPECIFIED && entry->uuid != uuidOf(prof))
            entry++;
        int service = entry->service;
        for (j = 0; j < mTrustedDevices.count(); j++) {
            if (address == mTrustedDevices[j].address) {
                trusted = true;
                break;
            }
        }
        trace.info(msgRestoreHistory, i, address.c_str(), enumName(serviceTypeNames, service),
                   trusted ? mTrustedDevices[j].m_8.c_str() : strUnknown, trusted ? strTrusted : strNotTrusted);
        if (trusted) {
            if (mask & service) {
                addReconnectTask(address, service);
            } else if (bit4(mask) && service == ST_SPP) {
                if (mTrustedDevices[j].m_8.mid(3) == CHBString(strBthsPrefix)) {
                    trace.info(msgRestoreExtra, address.c_str());
                    addReconnectTask(address, ST_TELEPHONY_HANDSET);
                }
            }
        }
    }
    if (mask & ST_SPP) {
        trace.info(msgRestoreBroken);
        for (j = 0; j < mTrustedDevices.count(); j++) {
            if (mTrustedDevices[j].m_8.mid(3) == CHBString(strBthsPrefix)) {
                addReconnectTask(mTrustedDevices[j].address, ST_SPP);
                if (bit4(mask))
                    addReconnectTask(mTrustedDevices[j].address, ST_TELEPHONY_HANDSET);
            }
        }
    }
    logReconnectLists();
}

template void CHBList<CReconnectElement>::insert(int index, int n, const CReconnectElement *values);

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const char nameLogReconnectLists[] __asm__("s_09651858");
extern const char nameReconnectListsRemove[] __asm__("s_096518a4");
extern const char nameReconnectListsRestore[] __asm__("s_096518f4");
extern const char nameRemoveFromReconnectLists[] __asm__("s_09651944");
extern const char nameDeleteElement[] __asm__("s_09651998");
extern const char nameDeleteReconnectTasks[] __asm__("s_096519e0");
extern const char nameDeleteAllReconnectTasks[] __asm__("s_09651a30");
extern const char nameFetchReconnectingServices[] __asm__("s_09651a84");
extern const char nameGetLRUHeadset[] __asm__("s_09651ad8");
extern const char nameGetNextValidElement[] __asm__("s_09651b20");
extern const char nameGetNextListElement[] __asm__("s_09651b70");
extern const char nameNextReconnectStage[] __asm__("s_09651bbc");
extern const char nameAddReconnectTask[] __asm__("s_09651c08");
extern const char nameRemoveUntrustedDevices[] __asm__("s_09651c54");
extern const char nameLogAll[] __asm__("s_09651ca4");
void staticInit(int initialize, int priority) __asm__("FUN_088113b0");

void staticInit(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceLogReconnectLists, nameLogReconnectLists);
    if (int c = g)
        traceInfoInit(&traceReconnectListsRemove, nameReconnectListsRemove);
    if (int c = g)
        traceInfoInit(&traceReconnectListsRestore, nameReconnectListsRestore);
    if (int c = g)
        traceInfoInit(&traceRemoveFromReconnectLists, nameRemoveFromReconnectLists);
    if (int c = g)
        traceInfoInit(&traceDeleteElement, nameDeleteElement);
    if (int c = g)
        traceInfoInit(&traceDeleteReconnectTasks, nameDeleteReconnectTasks);
    if (int c = g)
        traceInfoInit(&traceDeleteAllReconnectTasks, nameDeleteAllReconnectTasks);
    if (int c = g)
        traceInfoInit(&traceFetchReconnectingServices, nameFetchReconnectingServices);
    if (int c = g)
        traceInfoInit(&traceGetLRUHeadset, nameGetLRUHeadset);
    if (int c = g)
        traceInfoInit(&traceGetNextValidElement, nameGetNextValidElement);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceGetNextListElement, nameGetNextListElement);
    if (int c = g)
        traceInfoInit(&traceNextReconnectStage, nameNextReconnectStage);
    if (int c = g)
        traceInfoInit(&traceAddReconnectTask, nameAddReconnectTask);
    if (int c = g)
        traceInfoInit(&traceRemoveUntrustedDevices, nameRemoveUntrustedDevices);
    if (int c = g)
        traceInfoInit(&traceLogAll, nameLogAll);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceLogAll);
    if (int c = g)
        traceInfoFini(&traceRemoveUntrustedDevices);
    if (int c = g)
        traceInfoFini(&traceAddReconnectTask);
    if (int c = g)
        traceInfoFini(&traceNextReconnectStage);
    if (int c = g)
        traceInfoFini(&traceGetNextListElement);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceGetNextValidElement);
    if (int c = g)
        traceInfoFini(&traceGetLRUHeadset);
    if (int c = g)
        traceInfoFini(&traceFetchReconnectingServices);
    if (int c = g)
        traceInfoFini(&traceDeleteAllReconnectTasks);
    if (int c = g)
        traceInfoFini(&traceDeleteReconnectTasks);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceDeleteElement);
    if (int c = g)
        traceInfoFini(&traceRemoveFromReconnectLists);
    if (int c = g)
        traceInfoFini(&traceReconnectListsRestore);
    if (int c = g)
        traceInfoFini(&traceReconnectListsRemove);
    if (int c = g)
        traceInfoFini(&traceLogReconnectLists);
}
