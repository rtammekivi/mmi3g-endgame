/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-builtin -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _Znaj=0x0807e760 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN15CBTBthsInstanceC1Ev=0x0880b678 _ZN17CBTPriorityObjectC1Ev=0x0880b690 _ZN17CBTPriorityObjectD1Ev=0x0880b6a8 _ZN17CBTPriorityObjectC1ERKS_=0x0880bcfc _ZN15CBTPriorityItemC1Ev=0x0880b844 _ZN15CBTPriorityItemD1Ev=0x0880b860 _ZN15CBTPriorityItemC1ERKiRK17CBTPriorityObject=0x0880c0fc _ZN13CBTBthsDeviceC1Ev=0x0880bcc4 _ZN7CHBListI13CBTBthsDeviceEC1Ev=0x0880bcdc _ZN7CHBListI13CBTBthsDeviceED1Ev=0x0880c0a4 _ZN7CHBListI13CBTBthsDeviceEixEi=0x0880c718 _ZN7CHBListI13CBTBthsDeviceE6insertEiiPKS0_=0x0880cca0 _Z10hbListCopyI13CBTBthsDeviceEvPT_PKS1_i=0x0880cc24 _ZN7CHBListI13CBTBthsDeviceE6appendERKS0_=0x0880ce08 _ZN7CHBListI15CBTPriorityItemEC1Ev=0x0880c118 _ZN7CHBListI15CBTPriorityItemED1Ev=0x0880c138 _ZNK7CHBListI15CBTPriorityItemEixEi=0x0880c190 _ZN7CHBListI15CBTPriorityItemEixEi=0x0880c6e0 _Z10hbListCopyI15CBTPriorityItemEvPT_PKS1_i=0x0880cfec _ZN7CHBListI15CBTPriorityItemE6insertEiiPKS0_=0x0880d068 _ZN7CHBListI15CBTPriorityItemE7reserveEi=0x0880d654 _ZN7CHBListI15CBTPriorityItemE6resizeEiRKS0_=0x0880d724 _ZN7CHBListI15CBTPriorityItemE5clearEv=0x0880d7a4 _ZNK13CHBSortedListI15CBTPriorityItem10CHBCompareIS0_EEixEi=0x0880c1c8 _ZN13CHBSortedListI15CBTPriorityItem10CHBCompareIS0_EED2Ev=0x0880ca20 _ZN13CHBSortedListI15CBTPriorityItem10CHBCompareIS0_EEC2Ei=0x0880cb20 _ZNK13CHBSortedListI15CBTPriorityItem10CHBCompareIS0_EE4findERKS0_=0x0880cf98 _ZN13CHBSortedListI15CBTPriorityItem10CHBCompareIS0_EE6insertERKS0_=0x0880d1d4 _ZN14CBTPriorityMapD1Ev=0x0880ca38 _ZN14CBTPriorityMapC1Ev=0x0880cb50 _ZN14CBTPriorityMap6insertERKiRK17CBTPriorityObject=0x0880d248 _ZN25CBluetoothPrioListHandlerD0Ev=0x0880ca50 _ZN25CBluetoothPrioListHandlerD1Ev=0x0880cab4 _ZN25CBluetoothPrioListHandlerC1Ev=0x0880d4a8 _ZNK10CHBCompareI15CBTPriorityItemE7compareERKS0_S3_=0x0880cb68 _ZN10CHBCompareI15CBTPriorityItemEC1Ev=0x0880cb10 _ZN10CHBCompareI15CBTPriorityItemEC1ERKS1_=0x0880cf88 _Z12hbLowerBoundI15CBTPriorityItem10CHBCompareIS0_EEiPKT_iRS4_RKT0_=0x0880cb84 _ZTV25CBluetoothPrioListHandler=0x0964d874 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBTrace.h"
#include "CBluetoothPresCtrl.h"

enum {
    TELD_NO_PHONE = 0,
    TELD_INTERNAL_SIM = 1,
    TELD_BTHS1 = 2,
    TELD_BTHS2 = 3,
    TELD_SIMAP = 4,
    TELD_HFP = 5
};
enum {
    ST_TELEPHONY_INTERNAL = 1,
    ST_TELEPHONY_HFP = 2,
    ST_TELEPHONY_SIMAP = 4,
    ST_TELEPHONY_HEADSET = 8,
    ST_TELEPHONY_HANDSET = 0x10,
    ST_SPP = 0x20000
};
enum { COD_BTHS = 0x600208, COD_MASK = 0x1fff, COD_HANDSET = 0x208 };
enum { CT_ALPHA = 0x212, CT_DIGIT = 0x20, CT_SPACE = 0x144 };

struct FILE;
extern "C" {
unsigned strlen(const char *s) __asm__("FUN_0804cc08");
int strncmp(const char *a, const char *b, unsigned n) __asm__("FUN_0804b0cc");
char *strncat(char *dst, const char *src, unsigned n) __asm__("FUN_0804b52c");
char *strtok(char *s, const char *delim) __asm__("FUN_0804b3dc");
int atoi(const char *s) __asm__("FUN_0804c9d8");
FILE *fopen(const char *path, const char *mode) __asm__("FUN_0804b778");
int fseek(FILE *f, long offset, int whence) __asm__("FUN_0804ab8c");
long ftell(FILE *f) __asm__("FUN_0804b8ac");
void rewind(FILE *f) __asm__("FUN_0804c700");
unsigned fread(void *p, unsigned size, unsigned n, FILE *f) __asm__("FUN_0804b5d4");
int fclose(FILE *f) __asm__("FUN_0804b98c");
extern const short *_Ctype __asm__("d_09a610f0");
}

inline int isalpha(int c)
{
    return _Ctype[c] & CT_ALPHA;
}

inline int isdigit(int c)
{
    return _Ctype[c] & CT_DIGIT;
}

inline int isspace(int c)
{
    return _Ctype[c] & CT_SPACE;
}

class CHBTraceArg;

class CHBTraceCommand {
public:
    void setResult(const CHBTraceArg &arg, const CHBString &value) __asm__("FUN_0807c2c4");
};

extern const CHBTraceInfo traceLogPriorityList __asm__("d_09cfc0b4");
extern const CHBTraceInfo traceUpdateBTHSSAP __asm__("d_09cfc0a8");
extern const CHBTraceInfo traceGetCollisiongroup __asm__("d_09cfc09c");
extern const CHBTraceInfo traceGetPriority __asm__("d_09cfc090");
extern const CHBTraceInfo traceLoadPriorityList __asm__("d_09cfc084");
extern const CHBTraceInfo traceParsePrioListContent __asm__("d_09cfc078");
extern const CHBTraceInfo traceParseConfigLine __asm__("d_09cfc06c");
extern const CHBTraceInfo traceParseConfigEntry __asm__("d_09cfc060");
extern const CHBTraceInfo traceUpdatePriorityList __asm__("d_09cfc054");
extern const CHBTraceInfo traceGetIdxOfPriorityName __asm__("d_09cfc048");
extern const CHBTraceInfo traceIsPriorityListValid __asm__("d_09cfc03c");
extern const CHBTraceInfo traceUpdateBTHSDeviceList __asm__("d_09cfc030");
extern const CHBTraceInfo traceIsBTHSDevice __asm__("d_09cfc024");
extern const CHBTraceInfo traceIsRemovedByUser __asm__("d_09cfc018");
extern const CHBTraceInfo traceSetRemovedByUser __asm__("d_09cfc00c");
extern const CHBTraceInfo traceSetPreferredBTHS __asm__("d_09cfc000");
extern const CHBTraceInfo traceAllocateBTHSInstID __asm__("d_09cfbff4");
extern const CHBTraceInfo traceGetBTHSInstID __asm__("d_09cfbfe8");
extern const CHBTraceInfo traceGetBthsBtDeviceAddress __asm__("d_09cfbfdc");
extern const CHBTraceInfo traceRemoveInstance __asm__("d_09cfbfd0");
extern CHBTraceCommand cmdGetBTHSinstances __asm__("d_09cfbfb4");
extern const CHBTraceArg argInstance1 __asm__("d_09cfbfac");
extern const CHBTraceArg argInstance2 __asm__("d_09cfbfa4");
extern CHBString nameInternalSim __asm__("d_09cfbfa0");
extern CHBString nameHfp __asm__("d_09cfbf9c");
extern CHBString nameBths1 __asm__("d_09cfbf98");
extern CHBString nameBths2 __asm__("d_09cfbf94");
extern CHBString nameSimapme __asm__("d_09cfbf90");
extern CHBString nameBths1Apap __asm__("d_09cfbf8c");
extern CHBString nameBths2Apap __asm__("d_09cfbf88");
extern CHBString nameHeadset __asm__("d_09cfbf84");
extern CBluetoothPrioListHandler *s_prioListHandler __asm__("d_09a3ba48");
extern const CHBString emptyBTDeviceAddress __asm__("d_09a6b4c0");

extern const CEnumName serviceTypeNames[] __asm__("d_0964f5ac");
extern const CEnumName telDeviceNames[] __asm__("d_0964f564");
extern const char strEmpty[] __asm__("d_0964dfa8");
extern const char strYes[] __asm__("d_0964e27c");
extern const char strNo[] __asm__("d_0964e280");
extern const char strComma[] __asm__("d_0964e370");
extern const char strRead[] __asm__("d_0964ee28");
extern const char sourceFilePrioListHandler[] __asm__("s_0964e8f8");
extern const char msgGetAddress[] __asm__("s_0964dad4");
extern const char msgGetAddressWrongInstId[] __asm__("s_0964db18");
extern const char msgGetAddressInst1[] __asm__("s_0964db64");
extern const char msgGetAddressInst2[] __asm__("s_0964dbb4");
extern const char msgPreferredReplaced[] __asm__("s_0964dc04");
extern const char msgAllocateCurrent[] __asm__("s_0964dc4c");
extern const char msgAllocateAlreadyInst1[] __asm__("s_0964dcb8");
extern const char msgAllocateAlreadyInst2[] __asm__("s_0964dd0c");
extern const char msgAllocateUnsupported[] __asm__("s_0964dd60");
extern const char msgAllocatePreferredInst1[] __asm__("s_0964ddb4");
extern const char msgAllocatePreferredOccupied[] __asm__("s_0964de08");
extern const char msgAllocatePreferredNoFree[] __asm__("s_0964de6c");
extern const char msgAllocateNoFree[] __asm__("s_0964ded0");
extern const char msgAllocateResult[] __asm__("s_0964df2c");
extern const char msgRemoveInst1[] __asm__("s_0964df6c");
extern const char msgRemoveInst2[] __asm__("s_0964dfac");
extern const char msgGetInstIdInst1[] __asm__("s_0964dfe8");
extern const char msgGetInstIdInst2[] __asm__("s_0964e030");
extern const char msgGetInstIdResult[] __asm__("s_0964e078");
extern const char msgEntryNull[] __asm__("s_0964e0c8");
extern const char msgEntry[] __asm__("s_0964e100");
extern const char keyCollisionGrp[] __asm__("s_0964e13c");
extern const char msgEntryCollisionGroup[] __asm__("s_0964e14c");
extern const char msgEntryValue[] __asm__("s_0964e18c");
extern const char msgEntryInvalid[] __asm__("s_0964e1bc");
extern const char keyPriority[] __asm__("s_0964e1f8");
extern const char msgEntryPriority[] __asm__("s_0964e204");
extern const char msgEntryKeyWordNotFound[] __asm__("s_0964e23c");
extern const char msgEntryError[] __asm__("s_0964e284");
extern const char msgLineParse[] __asm__("s_0964e2bc");
extern const char msgLineNull[] __asm__("s_0964e300");
extern const char msgLine[] __asm__("s_0964e338");
extern const char keyInternalSim[] __asm__("s_0964e374");
extern const char msgLineInternalSim[] __asm__("s_0964e380");
extern const char keyHfp[] __asm__("d_0964e3b8");
extern const char msgLineHfp[] __asm__("s_0964e3bc");
extern const char keyBths1[] __asm__("s_0964e3ec");
extern const char msgLineBths1[] __asm__("s_0964e3f4");
extern const char keyBths2[] __asm__("s_0964e428");
extern const char msgLineBths2[] __asm__("s_0964e430");
extern const char keySimapme[] __asm__("s_0964e464");
extern const char msgLineSimapme[] __asm__("s_0964e46c");
extern const char keyHeadset[] __asm__("s_0964e4a0");
extern const char msgLineHeadset[] __asm__("s_0964e4a8");
extern const char msgLineNotSupported[] __asm__("s_0964e4dc");
extern const char msgLineToken[] __asm__("s_0964e524");
extern const char msgIdxName[] __asm__("s_0964e554");
extern const char msgIdxResult[] __asm__("s_0964e58c");
extern const char msgPriorityNotSupported[] __asm__("s_0964e5c8");
extern const char msgPriorityResult[] __asm__("s_0964e5e4");
extern const char msgCollisiongroup2[] __asm__("s_0964e620");
extern const char msgCollisiongroupTelDevice[] __asm__("s_0964e668");
extern const char msgCollisiongroupNotSupported[] __asm__("s_0964e6b0");
extern const char msgCollisiongroup1[] __asm__("s_0964e700");
extern const char msgSetRemovedByUser[] __asm__("s_0964e80c");
extern const char msgIsBTHSDevice[] __asm__("s_0964e898");
extern const char msgPriorityUnsupportedInstId[] __asm__("s_0964e8c8");
extern const char msgUpdateDetected[] __asm__("s_0964e918");
extern const char msgUpdateAlready[] __asm__("s_0964e978");
extern const char msgUpdateAdd[] __asm__("s_0964e9cc");
extern const char msgUpdatePriorityList[] __asm__("s_0964ea18");
extern const char msgUpdateAdding[] __asm__("s_0964ea4c");
extern const char msgUpdateAlreadyInList[] __asm__("s_0964eaac");
extern const char msgUpdateNotValid[] __asm__("s_0964eafc");
extern const char msgContentNull[] __asm__("s_0964eb40");
extern const char msgContent[] __asm__("s_0964eb88");
extern const char msgContentLine[] __asm__("s_0964ebc8");
extern const char msgContentSuccess[] __asm__("s_0964ec04");
extern const char msgLoad[] __asm__("s_0964ed7c");
extern const char pathBTPriorityList[] __asm__("s_0964edc8");
extern const char msgLoadPath[] __asm__("s_0964edec");
extern const char msgLoadNoFile[] __asm__("s_0964ee2c");
extern const char msgLoadContent[] __asm__("s_0964ee40");

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFilePrioListHandler);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template <class T> void CHBList<T>::append(const T &value)
{
    insert(m_count, 1, &value);
}

CBTBthsInstance::CBTBthsInstance()
{
}

CBTPriorityObject::CBTPriorityObject()
{
}

CBTPriorityObject::~CBTPriorityObject()
{
}

CBTPriorityItem::CBTPriorityItem() : collisionGroup(0)
{
}

CBTPriorityItem::~CBTPriorityItem()
{
}

CBTPriorityObject &CBTPriorityObject::operator=(const CBTPriorityObject &object)
{
    btPriorityName = object.btPriorityName;
    priority = object.priority;
    collisionGroup = object.collisionGroup;
    service = object.service;
    btDeviceAddress = object.btDeviceAddress;
    type = object.type;
    return *this;
}

CBTPriorityItem &CBTPriorityItem::operator=(const CBTPriorityItem &item)
{
    if (this != &item) {
        collisionGroup = item.collisionGroup;
        object = item.object;
    }
    return *this;
}

CBTBthsDevice::CBTBthsDevice()
{
}

CBTPriorityObject::CBTPriorityObject(const CBTPriorityObject &object)
    : btPriorityName(object.btPriorityName), priority(object.priority), collisionGroup(object.collisionGroup),
      service(object.service), btDeviceAddress(object.btDeviceAddress), type(object.type)
{
}

CBTPriorityItem::CBTPriorityItem(const int &group, const CBTPriorityObject &object)
    : collisionGroup(group), object(object)
{
}

CBTBthsDevice &CBTBthsDevice::operator=(const CBTBthsDevice &device)
{
    address = device.address;
    removedByUser = device.removedByUser;
    return *this;
}

template <class T> CHBCompare<T>::CHBCompare()
{
}

template <class T> CHBCompare<T>::CHBCompare(const CHBCompare &compare)
{
}

template <> int CHBCompare<CBTPriorityItem>::compare(const CBTPriorityItem &a, const CBTPriorityItem &b) const
{
    if (a.collisionGroup > b.collisionGroup)
        return -1;
    return b.collisionGroup > a.collisionGroup;
}

template <class T, class C> int hbLowerBound(const T *first, int n, const T &value, const C &compare)
{
    int pos = 0;
    while (n > 0) {
        int half = n / 2;
        int next = half;
        if (compare.compare(first[pos + half], value) > 0) {
            next++;
            n -= next;
            pos += next;
            next = n;
        }
        n = next;
    }
    return pos;
}

template <class T, class C> CHBSortedList<T, C>::CHBSortedList(int multi) : m_multi(multi)
{
}

template <class T, class C> CHBSortedList<T, C>::~CHBSortedList()
{
}

template <class T, class C> const T &CHBSortedList<T, C>::operator[](int i) const
{
    return m_list[i];
}

template <class T, class C> int CHBSortedList<T, C>::find(const T &value) const
{
    C compare(m_compare);
    int n = m_list.m_count;
    return hbLowerBound(n > 0 ? &m_list[0] : 0, n, value, compare);
}

template <class T, class C> int CHBSortedList<T, C>::insert(const T &value)
{
    int inserted = 0;
    int pos = find(value);
    if (m_multi || pos >= m_list.m_count || m_compare.compare(m_list[pos], value) != 0) {
        m_list.insert(pos, 1, &value);
        inserted = 1;
    }
    return inserted;
}

CBTPriorityMap::CBTPriorityMap() : CHBSortedList<CBTPriorityItem, CHBCompare<CBTPriorityItem> >(1)
{
}

CBTPriorityMap::~CBTPriorityMap()
{
}

void CBTPriorityMap::insert(const int &group, const CBTPriorityObject &object)
{
    CHBSortedList<CBTPriorityItem, CHBCompare<CBTPriorityItem> >::insert(CBTPriorityItem(group, object));
}

CHBString CBluetoothPrioListHandler::getBthsBtDeviceAddress(unsigned char instId)
{
    CHBTrace trace(&traceGetBthsBtDeviceAddress);
    if (instId == 1) {
        trace.info(msgGetAddress, mRemoteInst1.address.c_str(), 1);
        return mRemoteInst1.address;
    }
    if (instId == 2) {
        trace.info(msgGetAddress, mRemoteInst2.address.c_str(), 2);
        return mRemoteInst2.address;
    }
    trace.error(msgGetAddressWrongInstId, instId);
    trace.error(msgGetAddressInst1, mRemoteInst1.address.c_str(), enumName(serviceTypeNames, mRemoteInst1.service));
    trace.error(msgGetAddressInst2, mRemoteInst2.address.c_str(), enumName(serviceTypeNames, mRemoteInst2.service));
    return emptyBTDeviceAddress;
}

int cmdGetBTHSinstancesHandler() __asm__("FUN_0880b7d0");

int cmdGetBTHSinstancesHandler()
{
    if (s_prioListHandler) {
        cmdGetBTHSinstances.setResult(argInstance1, s_prioListHandler->getBthsBtDeviceAddress(1));
        cmdGetBTHSinstances.setResult(argInstance2, s_prioListHandler->getBthsBtDeviceAddress(2));
    }
    return 0;
}

void CBluetoothPrioListHandler::setPreferredBTHS(const CHBString &address)
{
    CHBTrace trace(&traceSetPreferredBTHS);
    if (mPreferredBTHS != address) {
        trace.info(msgPreferredReplaced, mPreferredBTHS.c_str(), address.c_str());
        mPreferredBTHS = address;
    }
}

int CBluetoothPrioListHandler::allocateBTHSInstID(const CHBString &address, const int &service)
{
    CHBTrace trace(&traceAllocateBTHSInstID);
    int instId = 0;
    trace.info(msgAllocateCurrent, mRemoteInst1.address.c_str(), mRemoteInst2.address.c_str());
    if (mRemoteInst1.address == address) {
        trace.info(msgAllocateAlreadyInst1, address.c_str());
        return 1;
    }
    if (mRemoteInst2.address == address) {
        trace.info(msgAllocateAlreadyInst2, address.c_str());
        return 2;
    }
    if (((int)(service != ST_TELEPHONY_HANDSET) & (int)(service != ST_TELEPHONY_HEADSET)) != 0 && service != ST_SPP) {
        trace.error(msgAllocateUnsupported, enumName(serviceTypeNames, service), address.c_str());
        return 0;
    }
    if (mPreferredBTHS == address) {
        if (mRemoteInst1.service == 1) {
            trace.info(msgAllocatePreferredInst1, address.c_str());
            mRemoteInst1.address = address;
            mRemoteInst1.service = service;
            instId = 1;
        } else if (mRemoteInst2.service == 1) {
            trace.info(msgAllocatePreferredOccupied, address.c_str());
            mRemoteInst2.address = address;
            mRemoteInst2.service = service;
            instId = 2;
        } else {
            trace.info(msgAllocatePreferredNoFree, address.c_str());
        }
    } else if (mRemoteInst2.service == 1) {
        mRemoteInst2.address = address;
        mRemoteInst2.service = service;
        instId = 2;
    } else if (mRemoteInst1.service == 1) {
        mRemoteInst1.address = address;
        mRemoteInst1.service = service;
        instId = 1;
    } else {
        trace.error(msgAllocateNoFree, address.c_str());
        return 0;
    }
    trace.info(msgAllocateResult, address.c_str(), instId);
    return (unsigned char)instId;
}

bool CBluetoothPrioListHandler::removeInstance(const CHBString &address)
{
    bool removed = false;
    CHBTrace trace(&traceRemoveInstance);
    if (mRemoteInst1.address == address) {
        trace.info(msgRemoveInst1, address.c_str());
        mRemoteInst1.address = strEmpty;
        mRemoteInst1.service = 1;
        removed = true;
    } else if (mRemoteInst2.address == address) {
        trace.info(msgRemoveInst2, address.c_str());
        mRemoteInst2.address = strEmpty;
        mRemoteInst2.service = 1;
        removed = true;
    }
    return removed;
}

int CBluetoothPrioListHandler::getBTHSInstID(const CHBString &address)
{
    int instId = 0;
    CHBTrace trace(&traceGetBTHSInstID);
    bool found = false;
    if (!address.isEmpty()) {
        if (mRemoteInst1.address == address) {
            instId = 1;
            found = true;
        } else if (mRemoteInst2.address == address) {
            instId = 2;
            found = true;
        }
    }
    if (!found) {
        trace.error(msgGetInstIdInst1, mRemoteInst1.address.c_str(), enumName(serviceTypeNames, mRemoteInst1.service));
        trace.error(msgGetInstIdInst2, mRemoteInst2.address.c_str(), enumName(serviceTypeNames, mRemoteInst2.service));
    }
    trace.info(msgGetInstIdResult, address.c_str(), instId);
    return instId;
}

int CBluetoothPrioListHandler::parseConfigEntry(const char *pEntry)
{
    CHBTrace trace(&traceParseConfigEntry);
    if (pEntry == 0) {
        trace.info(msgEntryNull);
        return 0;
    }
    trace.info(msgEntry, pEntry);
    int error = 0;
    if (strncmp(pEntry, keyCollisionGrp, strlen(keyCollisionGrp)) == 0) {
        trace.info(msgEntryCollisionGroup);
        int value = atoi(pEntry + strlen(keyCollisionGrp));
        if (value != 0) {
            trace.info(msgEntryValue, value);
        } else {
            trace.info(msgEntryInvalid);
            error = 1;
        }
    } else if (strncmp(pEntry, keyPriority, strlen(keyPriority)) == 0) {
        trace.info(msgEntryPriority);
        int value = atoi(pEntry + strlen(keyPriority));
        if (value != 0) {
            trace.info(msgEntryValue, value);
            if (mObject.priority == 0)
                mObject.priority = value;
        } else {
            trace.info(msgEntryInvalid);
            error = 1;
        }
    } else {
        trace.info(msgEntryKeyWordNotFound);
        error = 1;
    }
    trace.info(msgEntryError, error ? strYes : strNo);
    return error;
}

void CBluetoothPrioListHandler::parseConfigLine(char *pLine)
{
    CHBTrace trace(&traceParseConfigLine);
    trace.info(msgLineParse);
    if (pLine == 0) {
        trace.info(msgLineNull);
        return;
    }
    trace.info(msgLine, pLine);
    char *token = strtok(pLine, strComma);
    if (token != 0) {
        if (strncmp(pLine, keyInternalSim, strlen(keyInternalSim)) == 0) {
            trace.info(msgLineInternalSim);
            mObject.btPriorityName = nameInternalSim;
        } else if (strncmp(pLine, keyHfp, strlen(keyHfp)) == 0) {
            trace.info(msgLineHfp);
            mObject.btPriorityName = nameHfp;
        } else if (strncmp(pLine, keyBths1, strlen(keyBths1)) == 0) {
            trace.info(msgLineBths1);
            mObject.btPriorityName = nameBths1;
        } else if (strncmp(pLine, keyBths2, strlen(keyBths2)) == 0) {
            trace.info(msgLineBths2);
            mObject.btPriorityName = nameBths2;
        } else if (strncmp(pLine, keySimapme, strlen(keySimapme)) == 0) {
            trace.info(msgLineSimapme);
            mObject.btPriorityName = nameSimapme;
        } else if (strncmp(pLine, keyHeadset, strlen(keyHeadset)) == 0) {
            trace.info(msgLineHeadset);
            mObject.btPriorityName = nameHeadset;
        } else {
            trace.info(msgLineNotSupported);
            return;
        }
        while (token != 0) {
            trace.info(msgLineToken, token);
            token = strtok(0, strComma);
            parseConfigEntry(token);
        }
    }
}

int CBluetoothPrioListHandler::getIdxOfPriorityName(const CHBString &name)
{
    int idx = -1;
    CHBTrace trace(&traceGetIdxOfPriorityName);
    trace.info(msgIdxName, name.c_str());
    int count = mPriorityList.count();
    CBTPriorityItem item;
    for (int i = 0; i != count; i++) {
        item = mPriorityList[i];
        if (name == item.object.btPriorityName) {
            idx = i;
            break;
        }
    }
    trace.info(msgIdxResult, idx);
    return idx;
}

int CBluetoothPrioListHandler::getPriority_3(const CHBString &name)
{
    CHBTrace trace(&traceGetCollisiongroup);
    int priority = -1;
    int count = mPriorityList.count();
    CBTPriorityItem item;
    for (int i = 0; i != count; i++) {
        item = mPriorityList[i];
        const CBTPriorityObject &object = item.object;
        if (object.btPriorityName == name) {
            priority = object.priority;
            break;
        }
    }
    return priority;
}

int CBluetoothPrioListHandler::getPriority_2(const int &telDevice)
{
    int priority = -1;
    CHBTrace trace(&traceGetPriority);
    switch (telDevice) {
    case TELD_INTERNAL_SIM:
        priority = getPriority_3(nameInternalSim);
        break;
    case TELD_BTHS1:
        priority = getPriority_3(nameBths1);
        break;
    case TELD_BTHS2:
        priority = getPriority_3(nameBths2);
        break;
    case TELD_SIMAP:
        priority = getPriority_3(nameSimapme);
        break;
    case TELD_HFP:
        priority = getPriority_3(nameHfp);
        break;
    case TELD_NO_PHONE:
        priority = 0;
        break;
    default:
        trace.error(msgPriorityNotSupported);
        break;
    }
    trace.info(msgPriorityResult, enumName(telDeviceNames, telDevice), priority);
    return priority;
}

int CBluetoothPrioListHandler::getCollisiongroup_2(const CHBString &name)
{
    int group = -1;
    CHBTrace trace(&traceGetCollisiongroup);
    int count = mPriorityList.count();
    CBTPriorityItem item;
    for (int i = 0; i != count; i++) {
        item = mPriorityList[i];
        if (item.object.btPriorityName == name) {
            group = item.collisionGroup;
            break;
        }
    }
    trace.info(msgCollisiongroup2, name.c_str(), group);
    return group;
}

int CBluetoothPrioListHandler::getCollisiongroupByTelDevice(const int &telDevice)
{
    int group = -1;
    CHBTrace trace(&traceGetCollisiongroup);
    trace.info(msgCollisiongroupTelDevice, enumName(telDeviceNames, telDevice));
    switch (telDevice) {
    case TELD_INTERNAL_SIM:
        group = getCollisiongroup_2(nameInternalSim);
        break;
    case TELD_BTHS1:
        group = getCollisiongroup_2(nameBths1);
        break;
    case TELD_BTHS2:
        group = getCollisiongroup_2(nameBths2);
        break;
    case TELD_SIMAP:
        group = getCollisiongroup_2(nameSimapme);
        break;
    case TELD_HFP:
        group = getCollisiongroup_2(nameHfp);
        break;
    case TELD_NO_PHONE:
        group = getCollisiongroup_2(nameHfp);
        break;
    default:
        trace.warning(msgCollisiongroupNotSupported, enumName(telDeviceNames, telDevice), group);
        break;
    }
    return group;
}

int CBluetoothPrioListHandler::getCollisiongroup_1(const int &service, const CHBString &address, const CHBString &name)
{
    int group = 0;
    CHBTrace trace(&traceGetCollisiongroup);
    int count = mPriorityList.count();
    CBTPriorityItem item;
    if (name != nameInternalSim) {
        for (int i = 0; i != count; i++) {
            item = mPriorityList[i];
            const CBTPriorityObject &object = item.object;
            if (service == object.service) {
                group = item.collisionGroup;
                break;
            }
        }
    } else {
        group = getCollisiongroup_2(nameInternalSim);
    }
    do {
        trace.info(msgCollisiongroup1, enumName(serviceTypeNames, service), address.c_str(), group);
    } while (0);
    return group;
}

void CBluetoothPrioListHandler::setRemovedByUser(const CHBString &address, const int &removed)
{
    CHBTrace trace(&traceSetRemovedByUser);
    int count = mBthsDevices.count();
    for (int i = 0; i < count; i++) {
        if (mBthsDevices[i].address == address) {
            mBthsDevices[i].removedByUser = removed;
            trace.info(msgSetRemovedByUser, mBthsDevices[i].address.c_str(), mBthsDevices[i].removedByUser);
            break;
        }
    }
}

bool CBluetoothPrioListHandler::isBTHSDevice(const CHBString &address)
{
    int found = 0;
    CHBTrace trace(&traceIsBTHSDevice);
    int count = mBthsDevices.count();
    for (int i = 0; i < count; i++) {
        if (mBthsDevices[i].address == address)
            found = 1;
    }
    trace.info(msgIsBTHSDevice, address.c_str(), found ? strYes : strNo);
    return found;
}

int CBluetoothPrioListHandler::getPriority(const int &service, const CHBString &address, const CHBString &name)
{
    int priority = -1;
    CHBTrace trace(&traceGetPriority);
    int count = mPriorityList.count();
    CBTPriorityItem item;
    if (name != nameInternalSim) {
        for (int i = 0; i != count; i++) {
            item = mPriorityList[i];
            if (service == ST_TELEPHONY_SIMAP) {
                if (isBTHSDevice(address)) {
                    int instId = getBTHSInstID(address);
                    switch (instId) {
                    case 1:
                        priority = getPriority_3(nameBths1);
                        break;
                    case 2:
                        priority = getPriority_3(nameBths2);
                        break;
                    default:
                        trace.error(msgPriorityUnsupportedInstId, instId);
                        break;
                    }
                } else {
                    priority = getPriority_3(nameSimapme);
                }
                break;
            } else if (service == ST_TELEPHONY_HANDSET) {
                int instId = getBTHSInstID(address);
                switch (instId) {
                case 1:
                    priority = getPriority_3(nameBths1Apap);
                    break;
                case 2:
                    priority = getPriority_3(nameBths2Apap);
                    break;
                default:
                    trace.error(msgPriorityUnsupportedInstId, instId);
                    break;
                }
                break;
            } else {
                const CBTPriorityObject &object = item.object;
                if (service == object.service) {
                    priority = object.priority;
                    break;
                }
            }
        }
    } else {
        getPriority_3(nameInternalSim);
    }
    return priority;
}

CBluetoothPrioListHandler::~CBluetoothPrioListHandler()
{
}

int CBluetoothPrioListHandler::updateBTHSDeviceList(CBTInquiryResult &result, int restricted)
{
    CHBTrace trace(&traceUpdateBTHSDeviceList);
    int count = mBthsDevices.count();
    int isBths = 0;
    int cod = result.classOfDevice.value();
    if (cod == COD_BTHS || (restricted && (cod & COD_MASK) == COD_HANDSET)) {
        isBths = 1;
        trace.info(msgUpdateDetected);
        bool found = false;
        for (int i = 0; i < count; i++) {
            if (mBthsDevices[i].address == result.device.getAddress()) {
                trace.info(msgUpdateAlready, result.device.getAddress().c_str());
                found = true;
                break;
            }
        }
        if (!found) {
            trace.info(msgUpdateAdd, result.device.getAddress().c_str());
            CBTBthsDevice device;
            device.address = result.device.getAddress();
            device.removedByUser = 0;
            mBthsDevices.append(device);
        }
    }
    return isBths;
}

void CBluetoothPrioListHandler::updatePriorityList(const CBTPriorityObject &object)
{
    CHBTrace trace(&traceUpdatePriorityList);
    trace.info(msgUpdatePriorityList, mObject.btPriorityName.c_str());
    mObject.btPriorityName = strEmpty;
    mObject.priority = 0;
    mObject.collisionGroup = 0;
    mObject.service = 1;
    mObject.btDeviceAddress = strEmpty;
    int valid = 0;
    {
        CHBString empty(strEmpty);
        if (object.btPriorityName != empty && object.priority > 0 && object.collisionGroup > 0)
            valid = 1;
    }
    if (valid) {
        if (getIdxOfPriorityName(object.btPriorityName) == -1) {
            trace.info(msgUpdateAdding);
            mPriorityList.insert(object.collisionGroup, object);
        } else {
            trace.info(msgUpdateAlreadyInList);
        }
    } else {
        trace.info(msgUpdateNotValid);
    }
}

int CBluetoothPrioListHandler::parsePrioListContent(const char *content)
{
    CHBTrace trace(&traceParsePrioListContent);
    if (content == 0 || *content == 0) {
        trace.info(msgContentNull);
        return 0;
    }
    trace.info(msgContent, content);
    const char *p = content;
    const char *start = content;
    if (*content == 0) {
        trace.info(msgContentNull);
        return 0;
    }
    char line[100];
    line[0] = 0;
    do {
        if (*p == ';') {
            trace.info(msgContentLine, strncat(line, start, p - start));
            mObject.btPriorityName = strEmpty;
            mObject.service = 1;
            mObject.priority = 0;
            mObject.collisionGroup = 0;
            mObject.btDeviceAddress = strEmpty;
            parseConfigLine(line);
            updatePriorityList(mObject);
            line[0] = 0;
            start = p + 1;
        }
        p++;
    } while (*p != 0);
    trace.info(msgContentSuccess, strYes);
    return 1;
}

CBluetoothPrioListHandler::CBluetoothPrioListHandler() : mPreferredBTHS(strEmpty)
{
    mRemoteInst2.address = strEmpty;
    mRemoteInst2.service = 1;
    mRemoteInst1.address = strEmpty;
    mRemoteInst1.service = 1;
    int group = -1;
    CBTPriorityObject object;
    group = 1;
    object.service = ST_TELEPHONY_INTERNAL;
    object.priority = 4;
    object.btPriorityName = nameInternalSim;
    object.btDeviceAddress = strEmpty;
    object.type = 0;
    mPriorityList.insert(group, object);
    object.priority = 1;
    object.service = ST_TELEPHONY_HFP;
    object.btPriorityName = nameHfp;
    object.btDeviceAddress = strEmpty;
    object.type = 2;
    mPriorityList.insert(group, object);
    object.priority = 3;
    object.service = ST_TELEPHONY_SIMAP;
    object.btPriorityName = nameBths1;
    object.btDeviceAddress = strEmpty;
    object.type = 1;
    mPriorityList.insert(group, object);
    object.priority = 3;
    object.service = ST_TELEPHONY_SIMAP;
    object.btPriorityName = nameBths2;
    object.btDeviceAddress = strEmpty;
    object.type = 1;
    mPriorityList.insert(group, object);
    object.priority = 2;
    object.service = ST_TELEPHONY_SIMAP;
    object.btPriorityName = nameSimapme;
    object.btDeviceAddress = strEmpty;
    object.type = 1;
    mPriorityList.insert(group, object);
    s_prioListHandler = this;
}

int CBluetoothPrioListHandler::loadPrioList()
{
    int result = 0;
    CHBTrace trace(&traceLoadPriorityList);
    trace.info(msgLoad);
    char buffer[1000];
    char content[1000];
    CHBString btPrioList(pathBTPriorityList);
    trace.info(msgLoadPath, btPrioList.c_str());
    FILE *pFile = fopen(btPrioList.c_str(), strRead);
    if (pFile == 0) {
        trace.error(msgLoadNoFile);
        return result;
    }
    char *data = buffer;
    fseek(pFile, 0, 2);
    int size = ftell(pFile);
    rewind(pFile);
    fread(data, 1, size, pFile);
    if (data[0] == 0) {
        fclose(pFile);
        return result;
    }
    *content = 0;
    for (int i = 0; i < size; i++) {
        if (isalpha(data[i]) || isdigit(data[i]) || !isspace(data[i]) || data[i] == ',' || data[i] == ';'
            || data[i] == '=')
            strncat(content, &data[i], 1);
    }
    fclose(pFile);
    mPriorityList.clear();
    trace.info(msgLoadContent, content);
    parsePrioListContent(content);
    result = 1;
    return result;
}

extern const char nameLogPriorityList[] __asm__("s_0964ee84");
extern const char nameUpdateBTHSSAP[] __asm__("s_0964eed4");
extern const char nameGetCollisiongroup[] __asm__("s_0964ef20");
extern const char nameGetPriority[] __asm__("s_0964ef70");
extern const char nameLoadPriorityList[] __asm__("s_0964efbc");
extern const char nameParsePrioListContent[] __asm__("s_0964f00c");
extern const char nameParseConfigLine[] __asm__("s_0964f060");
extern const char nameParseConfigEntry[] __asm__("s_0964f0b0");
extern const char nameUpdatePriorityList[] __asm__("s_0964f100");
extern const char nameGetIdxOfPriorityName[] __asm__("s_0964f150");
extern const char nameIsPriorityListValid[] __asm__("s_0964f1a4");
extern const char nameUpdateBTHSDeviceList[] __asm__("s_0964f1f8");
extern const char nameIsBTHSDevice[] __asm__("s_0964f24c");
extern const char nameIsRemovedByUser[] __asm__("s_0964f298");
extern const char nameSetRemovedByUser[] __asm__("s_0964f2e8");
extern const char nameSetPreferredBTHS[] __asm__("s_0964f338");
extern const char nameAllocateBTHSInstID[] __asm__("s_0964f388");
extern const char nameGetBTHSInstID[] __asm__("s_0964f3d8");
extern const char nameGetBthsBtDeviceAddress[] __asm__("s_0964f424");
extern const char nameRemoveInstance[] __asm__("s_0964f478");
extern const char cmdNameGetBTHSinstances[] __asm__("s_0964f4c4");
extern const char cmdHelpGetBTHSinstances[] __asm__("s_0964f4f8");
extern const char argNameInstance1[] __asm__("s_0964f534");
extern const char argNameInstance2[] __asm__("s_0964f540");
extern const char keyBths1Apap[] __asm__("s_0964f54c");
extern const char keyBths2Apap[] __asm__("s_0964f558");

typedef int (*CommandHandler)();

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void commandInit(CHBTraceCommand *cmd, CommandHandler handler, const char *name, const char *help) __asm__("FUN_0807c028");
void commandFini(CHBTraceCommand *cmd) __asm__("FUN_0807c174");
void resultInit(const CHBTraceArg *arg, CHBTraceCommand *cmd, const char *name, int type) __asm__("FUN_0807b6ec");
void resultFini(const CHBTraceArg *arg) __asm__("FUN_0807b710");
void stringInit(CHBString *s, const char *text) __asm__("FUN_08078040");
void stringFini(CHBString *s) __asm__("FUN_08077774");
void staticInit(int initialize, int priority) __asm__("FUN_0880d994");

void staticInit(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceLogPriorityList, nameLogPriorityList);
    if (int c = g)
        traceInfoInit(&traceUpdateBTHSSAP, nameUpdateBTHSSAP);
    if (int c = g)
        traceInfoInit(&traceGetCollisiongroup, nameGetCollisiongroup);
    if (int c = g)
        traceInfoInit(&traceGetPriority, nameGetPriority);
    if (int c = g)
        traceInfoInit(&traceLoadPriorityList, nameLoadPriorityList);
    if (int c = g)
        traceInfoInit(&traceParsePrioListContent, nameParsePrioListContent);
    if (int c = g)
        traceInfoInit(&traceParseConfigLine, nameParseConfigLine);
    if (int c = g)
        traceInfoInit(&traceParseConfigEntry, nameParseConfigEntry);
    if (int c = g)
        traceInfoInit(&traceUpdatePriorityList, nameUpdatePriorityList);
    if (int c = g)
        traceInfoInit(&traceGetIdxOfPriorityName, nameGetIdxOfPriorityName);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceIsPriorityListValid, nameIsPriorityListValid);
    if (int c = g)
        traceInfoInit(&traceUpdateBTHSDeviceList, nameUpdateBTHSDeviceList);
    if (int c = g)
        traceInfoInit(&traceIsBTHSDevice, nameIsBTHSDevice);
    if (int c = g)
        traceInfoInit(&traceIsRemovedByUser, nameIsRemovedByUser);
    if (int c = g)
        traceInfoInit(&traceSetRemovedByUser, nameSetRemovedByUser);
    if (int c = g)
        traceInfoInit(&traceSetPreferredBTHS, nameSetPreferredBTHS);
    if (int c = g)
        traceInfoInit(&traceAllocateBTHSInstID, nameAllocateBTHSInstID);
    if (int c = g)
        traceInfoInit(&traceGetBTHSInstID, nameGetBTHSInstID);
    if (int c = g)
        traceInfoInit(&traceGetBthsBtDeviceAddress, nameGetBthsBtDeviceAddress);
    if (int c = g)
        traceInfoInit(&traceRemoveInstance, nameRemoveInstance);
    g = priority == k && initialize == 1;
    if (int c = g)
        commandInit(&cmdGetBTHSinstances, (CommandHandler)cmdGetBTHSinstancesHandler, cmdNameGetBTHSinstances, cmdHelpGetBTHSinstances);
    if (int c = g)
        resultInit(&argInstance1, &cmdGetBTHSinstances, argNameInstance1, 2);
    if (int c = g)
        resultInit(&argInstance2, &cmdGetBTHSinstances, argNameInstance2, 2);
    if (int c = g)
        stringInit(&nameInternalSim, keyInternalSim);
    if (int c = g)
        stringInit(&nameHfp, keyHfp);
    if (int c = g)
        stringInit(&nameBths1, keyBths1);
    if (int c = g)
        stringInit(&nameBths2, keyBths2);
    if (int c = g)
        stringInit(&nameSimapme, keySimapme);
    if (int c = g)
        stringInit(&nameBths1Apap, keyBths1Apap);
    if (int c = g)
        stringInit(&nameBths2Apap, keyBths2Apap);
    g = priority == k && initialize == 1;
    if (int c = g)
        stringInit(&nameHeadset, keyHeadset);
    g = priority == k && initialize == 0;
    if (int c = g)
        stringFini(&nameHeadset);
    if (int c = g)
        stringFini(&nameBths2Apap);
    if (int c = g)
        stringFini(&nameBths1Apap);
    if (int c = g)
        stringFini(&nameSimapme);
    if (int c = g)
        stringFini(&nameBths2);
    if (int c = g)
        stringFini(&nameBths1);
    if (int c = g)
        stringFini(&nameHfp);
    if (int c = g)
        stringFini(&nameInternalSim);
    if (int c = g)
        resultFini(&argInstance2);
    g = priority == k && initialize == 0;
    if (int c = g)
        resultFini(&argInstance1);
    g = priority == k && initialize == 0;
    if (int c = g)
        commandFini(&cmdGetBTHSinstances);
    if (int c = g)
        traceInfoFini(&traceRemoveInstance);
    if (int c = g)
        traceInfoFini(&traceGetBthsBtDeviceAddress);
    if (int c = g)
        traceInfoFini(&traceGetBTHSInstID);
    if (int c = g)
        traceInfoFini(&traceAllocateBTHSInstID);
    if (int c = g)
        traceInfoFini(&traceSetPreferredBTHS);
    if (int c = g)
        traceInfoFini(&traceSetRemovedByUser);
    if (int c = g)
        traceInfoFini(&traceIsRemovedByUser);
    if (int c = g)
        traceInfoFini(&traceIsBTHSDevice);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceUpdateBTHSDeviceList);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceIsPriorityListValid);
    if (int c = g)
        traceInfoFini(&traceGetIdxOfPriorityName);
    if (int c = g)
        traceInfoFini(&traceUpdatePriorityList);
    if (int c = g)
        traceInfoFini(&traceParseConfigEntry);
    if (int c = g)
        traceInfoFini(&traceParseConfigLine);
    if (int c = g)
        traceInfoFini(&traceParsePrioListContent);
    if (int c = g)
        traceInfoFini(&traceLoadPriorityList);
    if (int c = g)
        traceInfoFini(&traceGetPriority);
    if (int c = g)
        traceInfoFini(&traceGetCollisiongroup);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceUpdateBTHSSAP);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceLogPriorityList);
}
