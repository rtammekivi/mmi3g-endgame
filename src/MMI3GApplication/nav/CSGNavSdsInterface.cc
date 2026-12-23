/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CSGNavSdsInterface.h"

extern const CHBInterfaceEvents events __asm__("d_09d0fb04");

enum {
    RESPONSE_SET_DESTINATION = 0x80000000,
    RESPONSE_FILE_INFO,
    RESPONSE_COUNTRY_CONTENT,
    RESPONSE_FILE_GET,
    RESPONSE_FILE_TYPE,
    RESPONSE_FILE_LIST,
    RESPONSE_ITEM_CHECK,
    RESPONSE_SET_CURRENT_LD,
    RESPONSE_LOCATION,
    RESPONSE_FILE_NAME,
    RESPONSE_POI_FILTER,
    RESPONSE_POI_ATTRIBUTE,
    FIRST_ATTRIBUTE = 0xc0000000,
    ATTRIBUTE_SELECTION_LEVEL = 0xc0000000,
    ATTRIBUTE_CALL_RESULT,
    ATTRIBUTE_GUIDANCE_STATUS,
    ATTRIBUTE_STOPOVER_STATUS,
    ATTRIBUTE_POI_STATUS,
    ATTRIBUTE_CURRENT_LD
};

enum { REQUEST_FILE_FROM_DBID = 7, ANY_RESPONSE = 0x80000001 };

int CSGNavSdsProxy::requestFileFromDBID(void *listener, const CHBString &coding, const CNavDatabaseId &id,
                                        const CHBString &language, const CHBString &fileName, const CHBString &columns)
{
    subscribe(ANY_RESPONSE, ++m_sequence, listener);
    CSGNavSdsRequest *request = createRequest(REQUEST_FILE_FROM_DBID);
    CSGNavSdsParameters &parameters = request->m_parameters;
    parameters.m_coding = coding;
    parameters.m_databaseId = id;
    parameters.m_language = language;
    parameters.m_fileName = fileName;
    parameters.m_columns = columns;
    request->m_requestSequence = m_sequence;
    post(request);
    return m_sequence;
}

void CSGNavSdsProxy::handleMessage(const CSGNavSdsMessage &message)
{
    unsigned id = message.m_id;
    unsigned attribute = id;
    unsigned type = message.m_type;
    int valid = 0;
    switch (type) {
    case CHBInterfaceMessage::ATTRIBUTE:
        valid = 1;
    case CHBInterfaceMessage::ATTRIBUTE_ERROR:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case CHBInterfaceMessage::INTERFACE_VERSION:
                m_version = message.interfaceVersion();
                break;
            case ATTRIBUTE_SELECTION_LEVEL:
                m_selectionLevel = message.data().selectionLevel();
                break;
            case ATTRIBUTE_CALL_RESULT:
                m_callResult = message.data().callResult();
                break;
            case ATTRIBUTE_GUIDANCE_STATUS:
                m_guidanceStatus = message.data().guidanceStatus();
                break;
            case ATTRIBUTE_STOPOVER_STATUS:
                m_stopoverStatus = message.data().stopoverStatus();
                break;
            case ATTRIBUTE_POI_STATUS:
                m_poiStatus = message.data().poiStatus();
                break;
            case ATTRIBUTE_CURRENT_LD:
                m_currentLD = message.data().currentLD();
                break;
            }
        }
        break;
    case CHBInterfaceMessage::RESPONSE:
        valid = 1;
    case CHBInterfaceMessage::RESPONSE_ERROR:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case RESPONSE_LOCATION:
                m_locationResult = message.data().locationResult();
                break;
            case RESPONSE_FILE_LIST:
                m_fileTypes = message.data().fileTypes();
                m_languages = message.data().languages();
                m_fileSize = message.data().fileSize();
                m_format = message.data().format();
                break;
            case RESPONSE_FILE_NAME:
                m_fileName = message.data().fileName();
                break;
            case RESPONSE_FILE_GET:
                m_fileName = message.data().fileName();
                m_destinationResult = message.data().destinationResult();
                m_fileSize = message.data().fileSize();
                break;
            case RESPONSE_COUNTRY_CONTENT:
                m_destinationStatus = message.data().destinationStatus();
                m_destinationType = message.data().destinationType();
                m_destinationValue = message.data().destinationValue();
                break;
            case RESPONSE_SET_DESTINATION:
                m_fileName = message.data().fileName();
                m_fileStatus = message.data().fileStatus();
                m_fileType = message.data().fileType();
                m_fileTransfer = message.data().fileTransfer();
                break;
            case RESPONSE_FILE_INFO:
                m_fileName = message.data().fileName();
                m_fileSize = message.data().fileSize();
                break;
            case RESPONSE_FILE_TYPE:
                m_countryContent = message.data().countryContent();
                break;
            case RESPONSE_ITEM_CHECK:
                m_itemCheck = message.data().itemCheck();
                break;
            case RESPONSE_SET_CURRENT_LD:
                break;
            case RESPONSE_POI_FILTER:
                m_poiFilterResult = message.data().poiFilterResult();
                break;
            case RESPONSE_POI_ATTRIBUTE:
                m_poiAttributeResult = message.data().poiAttributeResult();
                break;
            }
        }
        break;
    case CHBInterfaceMessage::REQUEST_REJECTED:
    case CHBInterfaceMessage::REQUEST_FAILED: {
        unsigned response = events.m_responses[id];
        if (response < FIRST_ATTRIBUTE) {
            setAttributeState(response, 1);
            attribute = response;
        }
        break;
    }
    }
    dispatch(attribute, id, type, message.m_sequence);
}
