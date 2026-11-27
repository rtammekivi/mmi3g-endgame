CBTCarInfoNotificationHandler::~CBTCarInfoNotificationHandler()
{
    CHBTrace trace(&traceDtor);
    m_onOff->detach(this);
    m_onOff->release();
    m_powerManagement->detach(this);
    m_powerManagement->release();
    request(UPD_ID_ClampSignal, false);
    request(UPD_ID_VIN, false);
}

struct CServiceUuid {
    int service;
    short uuid;
};

extern const CServiceUuid serviceUuids[] __asm__("d_09651dac");
extern const char msgAddAdding[] __asm__("s_09651688");
extern const char msgAddAlready[] __asm__("s_096515d8");
extern const char msgAddNotReconnectable[] __asm__("s_09651574");
extern const char msgAddNotTrusted[] __asm__("s_09651504");
extern const char msgAddSkipSimap[] __asm__("s_09651630");
extern const char msgLRUFound[] __asm__("s_096512b4");
extern const char msgLRUIsHeadset[] __asm__("s_0965121c");
extern const char msgLRUNotTrusted[] __asm__("s_09651254");
extern const char msgRestoreBroken[] __asm__("s_096517fc");
extern const char msgRestoreExtra[] __asm__("s_096517a0");
extern const char msgRestoreHistory[] __asm__("s_09651754");
extern const char msgRestoreLooking[] __asm__("s_096516d0");
extern const char strBthsPrefix[] __asm__("s_0965162c");
extern const char strList1[] __asm__("s_0965154c");
extern const char strList2[] __asm__("s_09651554");
extern const char strList31[] __asm__("s_0965155c");
extern const char strList32[] __asm__("s_09651568");
extern const char strMoreThanOne[] __asm__("s_09651298");
extern const char strNo[] __asm__("s_09651294");
extern const char strNotTrusted[] __asm__("s_09651740");
extern const char strOnlyThis[] __asm__("s_096512a8");
extern const char strTrusted[] __asm__("s_09651738");
extern const char strUnknown[] __asm__("s_09651730");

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
                    if (address == CHBString(strEmpty))
                        address = headset;
                    else
                        moreThanOne = 1;
                    trusted = true;
                    break;
                }
            }
            if (!trusted)
                trace.info(msgLRUNotTrusted);
        }
    }
    trace.info(msgLRUFound, address == CHBString(strEmpty) ? strNo : moreThanOne ? strMoreThanOne : strOnlyThis);
    return moreThanOne;
}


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
        return;
    }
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
        if (mList31.count() < MAX_LIST_31) {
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
            && ((*list)[j].service == service || (service != ST_SPP && service != ST_TELEPHONY_HANDSET))) {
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
        return;
    }
    bool skip = false;
    if (mTrustedDevices[i].m_8.mid(3) == CHBString(strBthsPrefix) && service == ST_TELEPHONY_SIMAP)
        skip = true;
    if (skip) {
        trace.info(msgAddSkipSimap, address.c_str());
    } else {
        CReconnectElement element;
        element.address = address;
        element.service = service;
        trace.info(msgAddAdding, listName.c_str(), element.address.c_str(), enumName(serviceTypeNames, element.service));
        list->append(element);
    }
}

void CReconnectListHandler::reconnectListsRestore(int mask)
{
    CHBTrace trace(&traceReconnectListsRestore);
    trace.info(msgRestoreLooking, mask);
    for (int i = mHistory.count() - 1; i >= 0; i--) {
        CHBString address = mHistory[i].device.getAddress();
        bool trusted = false;
        const CServiceUuid *entry = serviceUuids;
        while (entry->service != ST_UNSPECIFIED && entry->uuid != (short)mHistory[i].profile.uuid)
            entry++;
        int service = entry->service;
        int j;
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
            } else if ((mask & ST_TELEPHONY_HANDSET) && service == ST_SPP) {
                if (mTrustedDevices[j].m_8.mid(3) == CHBString(strBthsPrefix)) {
                    trace.info(msgRestoreExtra, address.c_str());
                    addReconnectTask(address, ST_TELEPHONY_HANDSET);
                }
            }
        }
    }
    if (mask & ST_SPP) {
        trace.info(msgRestoreBroken);
        for (int j = 0; j < mTrustedDevices.count(); j++) {
            if (mTrustedDevices[j].m_8.mid(3) == CHBString(strBthsPrefix)) {
                addReconnectTask(mTrustedDevices[j].address, ST_SPP);
                if (mask & ST_TELEPHONY_HANDSET)
                    addReconnectTask(mTrustedDevices[j].address, ST_TELEPHONY_HANDSET);
            }
        }
    }
    logReconnectLists();
}

extern const char msgPasskeyResp[] __asm__("s_0964a4ec");
extern const char msgPasskeyRespNotRunning[] __asm__("s_0964a53c");
extern const char msgGetCounts[] __asm__("s_0964a57c");
extern const char msgStopTimer[] __asm__("s_0964a6e4");
extern const char msgStopStillRunning[] __asm__("s_0964a71c");
extern const char msgStopCradleCount[] __asm__("s_0964a768");
extern const char msgStopBthsCount[] __asm__("s_0964a7c0");
extern const char msgFsmRunning[] __asm__("s_0964a81c");
extern const char msgFsmStopTimer[] __asm__("s_0964a858");
extern const char msgFsmStillRunning[] __asm__("s_0964a890");
extern const char msgFsmCounts[] __asm__("s_0964a8dc");
extern const char msgFsmCradleCount[] __asm__("s_0964a918");
extern const char msgFsmBthsCount[] __asm__("s_0964a970");
extern const char msgFsmConnected[] __asm__("s_0964a9cc");
extern const char msgFsmWait[] __asm__("s_0964aa0c");
extern const char msgFsmStartTimer[] __asm__("s_0964aa50");
extern const char msgCradleCount[] __asm__("s_0964aa90");
extern const char msgCradleCountUnexpected[] __asm__("s_0964aac0");
extern const char msgCradleCountShortCut[] __asm__("s_0964ab20");
extern const char msgResponseUnexpected[] __asm__("s_0964abe8");
extern const char msgResponseItem[] __asm__("s_0964ac48");
extern const char msgResponseAd[] __asm__("s_0964ac4c");
extern const char msgResponseAdIndex[] __asm__("s_0964ac84");
extern const char msgStartTimer[] __asm__("s_0964acfc");
extern const char msgStartByte[] __asm__("s_0964ad38");
extern const char msgStartDatagram[] __asm__("s_0964ad40");

void hbSleep(int ms) __asm__("FUN_08080784");

void CBthsCradle::parseAddress(const char *text, unsigned char *out)
{
    unsigned char value = 0;
    unsigned char index = 6;
    while (*text && index) {
        char c = *text;
        if ((unsigned char)(c - '0') < 10) {
            value = value * 16 + c - '0';
        } else if ((unsigned char)(c - 'A') < 6) {
            value = value * 16 + c - 'A' + 10;
        } else if ((unsigned char)(c - 'a') < 6) {
            value = value * 16 + c - 'a' + 10;
        } else {
            out[--index] = value;
            value = 0;
        }
        text++;
    }
    if (index == 1)
        out[0] = value;
}

int CBthsCradle::parseHex(const char *text, int count, unsigned char *out)
{
    int ret = 0;
    for (; count > 0; count--) {
        unsigned char c = text[0];
        if ((unsigned char)(c - '0') < 10)
            *out = (c & 15) << 4;
        else if ((unsigned char)(c - 'A') < 6)
            *out = ((c + 9) & 15) << 4;
        else
            ret = 4;
        c = text[1];
        if ((unsigned char)(c - '0') < 10)
            *out++ += (c - '0') & 15;
        else if ((unsigned char)(c - 'A') < 6)
            *out++ += (c - 'A' + 10) & 15;
        else
            ret = 4;
        text += 2;
    }
    return ret;
}

const CBTPasskeyRequest *CBthsCradle::onPasskeyResp(const CHBString &address)
{
    CHBTrace trace(&traceOnPasskeyResp);
    trace.info(msgPasskeyResp, address.c_str(), mCurrentPasskeyReq.address.c_str(),
               mPendingPasskeyReq.address.c_str());
    if (!mAutopairingState) {
        trace.error(msgPasskeyRespNotRunning);
        mCurrentPasskeyReq.address = strEmpty;
        mPendingPasskeyReq.address = strEmpty;
        return 0;
    }
    if (mCurrentPasskeyReq.address == address) {
        if (!mPendingPasskeyReq.address.isEmpty()) {
            mCurrentPasskeyReq = mPendingPasskeyReq;
            mPendingPasskeyReq.address = strEmpty;
            return &mCurrentPasskeyReq;
        }
        mCurrentPasskeyReq.address = strEmpty;
    }
    return 0;
}

int CBthsCradle::getCounts(unsigned adHuc, unsigned vBatt)
{
    int count = 5;
    vBatt -= 3;
    CHBTrace trace(&traceGetCounts);
    unsigned vHuc = adHuc * 330000 / 255;
    unsigned value = vHuc / vBatt;
    if (value <= 2162) {
        if (value > 1219)
            count = 0;
        if (value > 1313)
            count = 1;
        if (value > 1426)
            count = 2;
        if (value > 1582)
            count = 3;
        if (value > 1795)
            count = 4;
    }
    trace.info(msgGetCounts, adHuc, vHuc, vBatt, value, count);
    return count;
}

void CBthsCradle::onIoctrlError()
{
    CHBTrace trace(&traceStopAutopairing);
    mIsMeassurementRunning = 0;
    trace.error(msgStopTimer);
    mTimerCradle.stop();
    mTimerRunning = 0;
    if (mTimerCradle.isActive())
        trace.error(msgStopStillRunning);
    mPassKey = strEmpty;
    if (mAutopairingState) {
        m_presCtrl->onFinishedBthsAutopairing();
        for (int i = 0; i < mAutopairingRequests.count(); i++) {
            int &handle = mAutopairingRequests[i];
            m_presCtrl->responseBthsAutopairing(handle);
        }
        mAutopairingRequests.resize(0, 0);
        mAutopairingState = AUTOPAIRING_IDLE;
    }
    for (int i = 0; i < mCradleCountRequests.count(); i++) {
        trace.info(msgStopCradleCount, mCradleCountRequests[i], mCradleCount);
        int &handle = mCradleCountRequests[i];
        m_presCtrl->responseGetCradleCount(handle, mCradleCount);
    }
    if (mCradleCountRequests.count())
        mCradleCountRequests.resize(0, 0);
    for (int i = 0; i < mBthsCountRequests.count(); i++) {
        trace.info(msgStopBthsCount, mBthsCountRequests[i], mBthsCount);
        int &handle = mBthsCountRequests[i];
        m_presCtrl->responseGetBthsInCradleCount(handle, mBthsCount);
    }
    if (mBthsCountRequests.count())
        mBthsCountRequests.resize(0, 0);
}

int CBthsCradle::meassurementFsm()
{
    CHBTrace trace(&traceMeassurementFsm);
    if (mIsMeassurementRunning != 0) {
        trace.info(msgFsmRunning, mIsMeassurementRunning);
    } else {
        trace.error(msgFsmStopTimer);
        mTimerCradle.stop();
        mTimerRunning = 0;
        if (mTimerCradle.isActive())
            trace.error(msgFsmStillRunning);
        trace.info(msgFsmCounts, mCradleCount, mBthsCount);
        for (int i = 0; i < mCradleCountRequests.count(); i++) {
            trace.info(msgFsmCradleCount, mCradleCountRequests[i], mCradleCount);
            int &handle = mCradleCountRequests[i];
            m_presCtrl->responseGetCradleCount(handle, mCradleCount);
        }
        if (mCradleCountRequests.count())
            mCradleCountRequests.resize(0, 0);
        for (int i = 0; i < mBthsCountRequests.count(); i++) {
            trace.info(msgFsmBthsCount, mBthsCountRequests[i], mBthsCount);
            int &handle = mBthsCountRequests[i];
            m_presCtrl->responseGetBthsInCradleCount(handle, mBthsCount);
        }
        if (mBthsCountRequests.count())
            mBthsCountRequests.resize(0, 0);
        if (mAutopairingState == AUTOPAIRING_MEASSUREMENT) {
            trace.info(msgFsmConnected, mConnectedBths, mBthsCount);
            mAutopairingState = AUTOPAIRING_RUNNING;
            if (mConnectedBths < mBthsCount) {
                mWaitForPowerUp = 1;
                mRetrailCounter = 0;
                switchOn();
                trace.info(msgFsmWait);
                trace.error(msgFsmStartTimer);
                mTimerCradle.start(5000, 1);
                mTimerRunning = 1;
            } else {
                onIoctrlError();
            }
        }
    }
    return 1;
}

void CBthsCradle::responseCradleCount(unsigned value)
{
    CHBTrace trace(&traceResponseCradleCount);
    trace.info(msgCradleCount, value);
    int unexpected = (mIsMeassurementRunning & MEASSUREMENT_HUC) == 0;
    if (unexpected) {
        trace.error(msgCradleCountUnexpected);
    } else {
        mIsMeassurementRunning &= ~MEASSUREMENT_HUC;
        if (value == 0xff) {
            trace.error(msgCradleCountShortCut);
            mCradleCount = 0;
            mBthsCount = 0;
        } else {
            mCradleCount = (int)value >> 4;
            mBthsCount = value & 15;
        }
        meassurementFsm();
    }
}

int CBthsCradle::onIoctrlResponse(int value)
{
    const CSPHPersistenceData &data = *(const CSPHPersistenceData *)value;
    CHBTrace trace(&traceResponseMeassurement);
    unsigned ad = 0;
    CHBString text;
    CHBString item;
    int unexpected = (mIsMeassurementRunning & MEASSUREMENT_HUC) == 0;
    if (unexpected) {
        trace.error(msgResponseUnexpected);
        return 0;
    }
    mMeassurementCount++;
    for (int i = 0; i < data.count(); i++) {
        item.format(msgResponseItem, (unsigned char)data[i]);
        text.append(item);
        ad += (unsigned char)data[i];
    }
    trace.info(msgResponseAd, text.c_str(), ad, EPSILON);
    for (int i = 0; i < 2; i++) {
        trace.info(msgResponseAdIndex, i, mAd[i]);
        if (difference(ad, mAd[i]) < EPSILON && getCounts(ad, 138) == getCounts(mAd[i], 138)) {
            mMeassurementCount = 0;
            mIsMeassurementRunning &= ~MEASSUREMENT_HUC;
            meassurementFsm();
            return 0;
        }
    }
    if (mMeassurementCounter++ < 30) {
        mAd[mAdIndex++] = ad;
        if (mAdIndex > 1)
            mAdIndex = 0;
        requestMeassurement(MEASSUREMENT_HUC);
    } else {
        onIoctrlError();
    }
    return 1;
}

int CBthsCradle::startAutopairing()
{
    CHBTrace trace(&traceStartAutopairing);
    unsigned char datagram[20];
    unsigned short words[10];
    unsigned char address[8];
    CSPHPersistenceData data(DATAGRAM_SIZE);
    char text[100];
    mAutopairingState = AUTOPAIRING_RUNNING;
    mCountExpected = mBthsCount;
    m_presCtrl->requestIoctrl(IOCTRL_HUC, 1, IOCTRL_START, data);
    hbSleep(1000);
    parseAddress(mBtDevAddress.c_str(), address);
    memset(datagram, 0, DATAGRAM_SIZE);
    datagram[0] = ((mSequence++ & 7) << 2) | 0x10;
    datagram[1] = 14;
    if (parseHex(mPassKey.c_str(), 8, datagram + 4) != 0) {
        onIoctrlError();
        return 4;
    }
    for (int i = 0; i < 6; i++)
        datagram[12 + i] = address[5 - i];
    unsigned short sum = 0;
    for (int i = 0; i < 9; i++) {
        words[i] = (datagram[2 * i] << 8) | datagram[2 * i + 1];
        sum += ~words[i];
    }
    datagram[2] = ~sum >> 8;
    datagram[3] = ~sum;
    trace.error(msgStartTimer, 6000);
    mTimerCradle.start(6000, 1);
    mTimerRunning = 1;
    for (int i = 0; i < DATAGRAM_SIZE; i++)
        sprintf(text + 5 * i, msgStartByte, datagram[i]);
    trace.info(msgStartDatagram, text);
    data.insert(0, DATAGRAM_SIZE, datagram);
    m_presCtrl->requestIoctrl(IOCTRL_HUC, 1, IOCTRL_DATAGRAM, data);
    return 0;
}
