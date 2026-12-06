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

extern const char msgAddAdding[] __asm__("s_09651688");
extern const char msgAddAlready[] __asm__("s_096515d8");
extern const char msgAddNotReconnectable[] __asm__("s_09651574");
extern const char msgAddNotTrusted[] __asm__("s_09651504");
extern const char msgAddSkipSimap[] __asm__("s_09651630");
extern const char strBthsPrefix[] __asm__("s_0965162c");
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
    }
}
