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

extern const char msgGetCounts[] __asm__("s_0964a57c");
extern const char msgResponseUnexpected[] __asm__("s_0964abe8");
extern const char msgResponseItem[] __asm__("s_0964ac48");
extern const char msgResponseAd[] __asm__("s_0964ac4c");
extern const char msgResponseAdIndex[] __asm__("s_0964ac84");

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

int CBthsCradle::onIoctrlResponse(int value)
{
    const CSPHPersistenceData &data = *(const CSPHPersistenceData *)value;
    CHBTrace trace(&traceResponseMeassurement);
    unsigned ad = 0;
    int i;
    CHBString text;
    CHBString item;
    int unexpected = (mIsMeassurementRunning & MEASSUREMENT_HUC) == 0;
    if (unexpected) {
        trace.error(msgResponseUnexpected);
        return 0;
    }
    mMeassurementCount++;
    for (i = 0; i < data.count(); i++) {
        item.format(msgResponseItem, (unsigned char)data[i]);
        text.append(item);
        ad += (unsigned char)data[i];
    }
    trace.info(msgResponseAd, text.c_str(), ad, EPSILON);
    for (i = 0; i < 2; i++) {
        trace.info(msgResponseAdIndex, i, mAd[i]);
        if (difference(ad, mAd[i]) < EPSILON && getCounts(ad, 138) == getCounts(mAd[i], 138)) {
            mMeassurementCount = 0;
            mIsMeassurementRunning &= ~MEASSUREMENT_HUC;
            meassurementFsm();
            return 0;
        }
    }
    if (mMeassurementCounter++ >= 30) {
        onIoctrlError();
    } else {
        mAd[mAdIndex++] = ad;
        if (mAdIndex > 1)
            mAdIndex = 0;
        requestMeassurement(MEASSUREMENT_HUC);
    }
    return 1;
}
