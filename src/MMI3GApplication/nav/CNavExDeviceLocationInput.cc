/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN14CNavByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN14CNavByteReaderD1Ev=0x08df0cec _ZN11CMostHandleC1Ev=0x08defd08 _ZN11CMostHandleD1Ev=0x08defd54 _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN18CNavSegmentIdValueC1Ev=0x081b030c _ZN18CNavSegmentIdValueD1Ev=0x081b0388 _ZN20CNavDeviationRequestC1Ev=0x08e3ddb4 _ZN20CNavDeviationRequestD1Ev=0x08e3ddd0 _ZN17CNavDeviationListC1Ev=0x08e3ecec _ZN17CNavDeviationListD1Ev=0x08e3ed6c hbEmptyString=0x09a31390 _ZN31CNavExDeviceLocationInputClientC1Ev=0x08e261dc _ZTV25CNavExDeviceLocationInput=0x098643e4 _ZN25CNavExDeviceLocationInputC1Ei=0x08e2622c */
#include "CNavExDeviceLocationInput.h"

extern const CHBTraceInfo requestSelectionCriteriaTrace __asm__("d_09d10a9c");
extern const char requestSelectionCriteriaErrorMessage[] __asm__("s_09864468");
extern const CHBTraceInfo requestLocationDescriptionTransformTrace __asm__("d_09d10a90");
extern const char requestLocationDescriptionTransformErrorMessage[] __asm__("s_0986449c");
extern const CHBTraceInfo requestValueSpellGetTrace __asm__("d_09d10a6c");
extern const char requestValueSpellGetErrorMessage[] __asm__("s_0986453c");
extern const CHBTraceInfo requestValueDetailGetTrace __asm__("d_09d10a60");
extern const char requestValueDetailGetErrorMessage[] __asm__("s_0986456c");
extern const CHBTraceInfo requestValueCountGetTrace __asm__("d_09d10a84");
extern const char requestValueCountGetErrorMessage[] __asm__("s_098644dc");
extern const CHBTraceInfo requestValueListGetTrace __asm__("d_09d10a78");
extern const char requestValueListGetErrorMessage[] __asm__("s_0986450c");
extern const CHBTraceInfo requestTryBestMatchTrace __asm__("d_09d10a54");
extern const char requestTryBestMatchErrorMessage[] __asm__("s_0986459c");
extern const CHBTraceInfo requestTryBestMatchPlusTrace __asm__("d_09d10a48");
extern const char requestTryBestMatchPlusErrorMessage[] __asm__("s_098645cc");
extern const CHBTraceInfo requestPrepareListTrace __asm__("d_09d10a3c");
extern const char requestPrepareListErrorMessage[] __asm__("s_09864600");
extern const CHBTraceInfo requestGetListInfoTrace __asm__("d_09d10a30");
extern const CHBTraceInfo requestTranslateListTrace __asm__("d_09d10a24");
extern const char requestTranslateListErrorMessage[] __asm__("s_09864920");
extern const CHBTraceInfo responseSelectionCriteriaDescriptionTrace __asm__("d_09d10a18");
extern const char responseSelectionCriteriaDescriptionErrorMessage[] __asm__("s_09864630");
extern const CHBTraceInfo responseSelectionCriteriaTrace __asm__("d_09d10a0c");
extern const char responseSelectionCriteriaErrorMessage[] __asm__("s_0986467c");
extern const CHBTraceInfo responseLocationDescriptionTransformTrace __asm__("d_09d10a00");
extern const char responseLocationDescriptionTransformErrorMessage[] __asm__("s_098646bc");
extern const CHBTraceInfo responseValueDetailGetTrace __asm__("d_09d109d0");
extern const char responseValueDetailGetErrorMessage[] __asm__("s_09864780");
extern const CHBTraceInfo responseValueCountGetTrace __asm__("d_09d109f4");
extern const char responseValueCountGetErrorMessage[] __asm__("s_09864708");
extern const CHBTraceInfo responseValueSpellGetTrace __asm__("d_09d109dc");
extern const char responseValueSpellGetErrorMessage[] __asm__("s_09864744");
extern const CHBTraceInfo responseTryBestMatchPlusTrace __asm__("d_09d109b8");
extern const char responseTryBestMatchPlusErrorMessage[] __asm__("s_098647bc");
extern const CHBTraceInfo responseTryBestMatchTrace __asm__("d_09d109c4");
extern const CHBTraceInfo responseTranslateListTrace __asm__("d_09d10994");
extern const char responseTranslateListErrorMessage[] __asm__("s_09864818");
extern const CHBTraceInfo responseGetListInfoTrace __asm__("d_09d109a0");
extern const char responseGetListInfoErrorMessage[] __asm__("s_09864854");
extern const CHBTraceInfo responseListStatusTrace __asm__("d_09d109ac");

CNavExDeviceLocationInput::CNavExDeviceLocationInput(int instance)
    : m_instance(instance), m_device(CNavExRemoteDevice::create(instance, &m_client, 0)), m_buffer(2048)
{
    registerClients();
}

int CNavExDeviceLocationInput::requestLI_SelectionCriteriaDescription(const CMostHandle &handle, int &language)
{
    CNavExSelectionCriteriaDescriptionFunction &function = m_device->selectionCriteriaDescription();
    if (handle.session() != 0xffff)
        language = function.language(handle.key());
    else
        language = function.language();
    return 1;
}

int CNavExDeviceLocationInput::requestLI_SelectionCriteria(const CMostHandle &handle, CNavLocationCriteria &criteria)
{
    CHBTrace trace(&requestSelectionCriteriaTrace);
    CNavExSelectionCriteriaFunction &function = m_device->selectionCriteria();
    CMostPayload payload;
    if (handle.isAcknowledged())
        payload = function.criteria(handle.key());
    else
        payload = function.criteria();
    int ok = criteria.parse(payload);
    if (!ok) {
        trace.info(requestSelectionCriteriaErrorMessage);
    }
    return ok;
}

int CNavExDeviceLocationInput::requestLI_LocationDescriptionTransform(const CMostHandle &handle, CNavLocationCriteria &criteria)
{
    CHBTrace trace(&requestLocationDescriptionTransformTrace);
    CNavExLocationDescriptionTransformFunction &function = m_device->locationDescriptionTransform();
    CMostPayload payload;
    if (handle.isAcknowledged())
        payload = function.criteria(handle.key());
    else
        payload = function.criteria();
    int ok = criteria.parse(payload);
    if (!ok) {
        criteria.clear();
        trace.info(requestLocationDescriptionTransformErrorMessage);
    }
    return ok;
}

int CNavExDeviceLocationInput::requestLI_ValueSpellGet(const CMostHandle &handle, CNavLocationCriteria &criteria)
{
    CHBTrace trace(&requestValueSpellGetTrace);
    CNavExValueSpellFunction &function = m_device->valueSpell();
    CMostPayload payload;
    if (handle.isAcknowledged())
        payload = function.criteria(handle.key());
    else
        payload = function.criteria();
    int ok = criteria.parse(payload);
    if (!ok) {
        criteria.clear();
        trace.info(requestValueSpellGetErrorMessage);
    }
    return ok;
}

int CNavExDeviceLocationInput::requestLI_ValueDetailGet(const CMostHandle &handle, CNavLocationCriteria &criteria)
{
    CHBTrace trace(&requestValueDetailGetTrace);
    CNavExValueDetailFunction &function = m_device->valueDetail();
    CMostPayload payload;
    if (handle.isAcknowledged())
        payload = function.criteria(handle.key());
    else
        payload = function.criteria();
    int ok = criteria.parse(payload);
    if (!ok) {
        criteria.clear();
        trace.info(requestValueDetailGetErrorMessage);
    }
    return ok;
}

int CNavExDeviceLocationInput::requestLI_ValueCountGet(const CMostHandle &handle, CNavLocationCriteria &criteria, int &type)
{
    int ok = 0;
    CHBTrace trace(&requestValueCountGetTrace);
    CNavExValueCountFunction &function = m_device->valueCount();
    type = 0;
    CMostPayload payload;
    if (handle.isAcknowledged())
        payload = function.criteria(handle.key());
    else
        payload = function.criteria();
    ok = criteria.parse(payload);
    if (ok) {
        CNavByteReader reader(payload);
        reader.readLong(type);
    } else {
        criteria.clear();
        type = 0;
        trace.info(requestValueCountGetErrorMessage);
    }
    return ok;
}

int CNavExDeviceLocationInput::requestLI_ValueListGet(const CMostHandle &handle, CNavLocationCriteria &criteria, int &start, unsigned char &count, unsigned char &mode)
{
    int ok = 0;
    CHBTrace trace(&requestValueListGetTrace);
    CNavExValueListFunction &function = m_device->valueList();
    start = 0;
    count = 0;
    mode = 0;
    CMostPayload payload;
    if (handle.isAcknowledged())
        payload = function.criteria(handle.key());
    else
        payload = function.criteria();
    ok = criteria.parse(payload);
    if (ok) {
        CNavByteReader reader(payload);
        reader.readLong(start);
        reader.readByte(count);
        reader.readByte(mode);
    } else {
        criteria.clear();
        start = 0;
        count = 0;
        mode = 0;
        trace.info(requestValueListGetErrorMessage);
    }
    return ok;
}

int CNavExDeviceLocationInput::requestLI_TryBestMatch(const CMostHandle &handle, unsigned char &mode, CNavLocationCriteria &criteria)
{
    CHBTrace trace(&requestTryBestMatchTrace);
    CNavExBestMatchFunction &function = m_device->bestMatch();
    CMostPayload payload;
    if (handle.isAcknowledged()) {
        long long key = handle.key();
        mode = function.mode(key);
        payload = function.criteria(key);
    } else {
        mode = function.mode();
        payload = function.criteria();
    }
    int ok = criteria.parse(payload);
    if (!ok) {
        criteria.clear();
        trace.info(requestTryBestMatchErrorMessage);
    }
    return ok;
}

int CNavExDeviceLocationInput::requestLI_TryBestMatchPlus(const CMostHandle &handle, int &start, int &count, int &type, unsigned char &mode, unsigned char &sorting, int &flags, CNavLocationCriteria &criteria)
{
    CHBTrace trace(&requestTryBestMatchPlusTrace);
    CNavExBestMatchPlusFunction &function = m_device->bestMatchPlus();
    CMostPayload payload;
    if (handle.isAcknowledged()) {
        long long key = handle.key();
        start = function.start(key);
        count = function.count(key);
        type = function.type(key);
        mode = function.mode(key);
        sorting = function.sorting(key);
        flags = function.flags(key);
        payload = function.criteria(key);
    } else {
        start = function.start();
        count = function.count();
        type = function.type();
        mode = function.mode();
        flags = function.flags();
        payload = function.criteria();
    }
    int ok = criteria.parse(payload);
    if (!ok) {
        criteria.clear();
        trace.info(requestTryBestMatchPlusErrorMessage);
    }
    return ok;
}

int CNavExDeviceLocationInput::requestSDS_PrepareList(CNavLocationCriteria &criteria, CHBString &name)
{
    CHBTrace trace(&requestPrepareListTrace);
    CNavExSpeechPrepareListFunction &function = m_device->speechPrepareList();
    CMostPayload payload;
    payload = function.criteria();
    int ok = criteria.parse(payload);
    {
        CNavByteReader reader(payload);
        reader.readText(4096, name);
    }
    if (!ok) {
        criteria.clear();
        trace.info(requestPrepareListErrorMessage);
    }
    return ok;
}

int CNavExDeviceLocationInput::requestSDS_GetListInfo(CNavLocationCriteria &criteria, CHBString &name, CHBString &language)
{
    CHBTrace trace(&requestGetListInfoTrace);
    CNavExSpeechListInfoFunction &function = m_device->speechListInfo();
    CMostPayload payload;
    payload = function.criteria();
    int ok = criteria.parse(payload);
    {
        CNavByteReader reader(payload);
        reader.readText(4096, name);
        reader.readText(4096, language);
    }
    if (!ok) {
        criteria.clear();
        trace.info(requestPrepareListErrorMessage);
    }
    return ok;
}

bool CNavExDeviceLocationInput::requestSDS_TranslateList(CNavTextList &entries, CHBString &name, CHBString &fromLanguage, CHBString &toLanguage)
{
    bool ok = true;
    CHBTrace trace(&requestTranslateListTrace);
    entries.clear();
    {
        CMostPayload payload(m_device->speechTranslateList().entries());
        CNavByteReader reader(payload);
        int count = 0;
        CHBString text;
        reader.readInt(count);
        for (int i = 0; !reader.hasError() && i < count; i++) {
            reader.readText(1024, text);
            entries.append(text);
        }
        if (reader.hasError()) {
            ok = false;
        } else {
            reader.readText(4096, name);
            reader.readText(4096, fromLanguage);
            reader.readText(4096, toLanguage);
        }
        if (reader.hasError())
            ok = false;
    }
    if (!ok) {
        entries.clear();
        trace.info(requestTranslateListErrorMessage);
    }
    return ok;
}

void CNavExDeviceLocationInput::responseLI_SelectionCriteriaDescription(const CMostHandle &handle, int description)
{
    CHBTrace trace(&responseSelectionCriteriaDescriptionTrace);
    int ok;
    CNavExSelectionCriteriaDescriptionFunction &function = m_device->selectionCriteriaDescription();
    if (handle.session() != 0xffff) {
        long long key = handle.key();
        ok = function.setDescription(key, description);
        if (ok)
            function.endSession(key);
    } else {
        ok = function.setDescription(description);
        if (ok) {
            function.setTarget(handle.target());
            function.send();
        }
    }
    if (!ok)
        trace.info(responseSelectionCriteriaDescriptionErrorMessage);
}

void CNavExDeviceLocationInput::responseLI_SelectionCriteria(const CMostHandle &handle, const CNavWritable &criteria)
{
    CHBTrace trace(&responseSelectionCriteriaTrace);
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    CNavExSelectionCriteriaFunction &function = m_device->selectionCriteria();
    int ok = criteria.write(buffer);
    if (ok) {
        if (handle.session() != 0xffff) {
            long long key = handle.key();
            ok = function.setCriteria(key, buffer);
            if (ok)
                function.endSession(key);
        } else {
            ok = function.setCriteria(buffer);
            if (ok) {
                function.setTarget(handle.target());
                function.send();
            }
        }
    }
    if (!ok)
        trace.info(responseSelectionCriteriaErrorMessage);
}

void CNavExDeviceLocationInput::responseLI_LocationDescriptionTransform(const CMostHandle &handle, const CNavWritable &location)
{
    CHBTrace trace(&responseLocationDescriptionTransformTrace);
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    CNavExLocationDescriptionTransformFunction &function = m_device->locationDescriptionTransform();
    int ok = location.write(buffer);
    if (ok) {
        if (handle.session() != 0xffff) {
            long long key = handle.key();
            ok = function.setLocation(key, buffer);
            if (ok)
                function.endSession(key);
        } else {
            ok = function.setLocation(buffer);
            if (ok) {
                function.setTarget(handle.target());
                function.send();
            }
        }
    }
    if (!ok)
        trace.info(responseLocationDescriptionTransformErrorMessage);
}

void CNavExDeviceLocationInput::responseLI_ValueDetailGet(const CMostHandle &handle, const CNavWritable &detail)
{
    CHBTrace trace(&responseValueDetailGetTrace);
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    buffer.writeCount(1);
    buffer.writeByte(19);
    int ok = detail.write(buffer);
    if (ok) {
        CNavExValueDetailFunction &function = m_device->valueDetail();
        if (handle.session() != 0xffff) {
            long long key = handle.key();
            ok = function.setDetail(key, buffer);
            if (ok)
                function.endSession(key);
        } else {
            ok = function.setDetail(buffer);
            if (ok) {
                function.setTarget(handle.target());
                function.send();
            }
        }
    }
    if (!ok)
        trace.info(responseValueDetailGetErrorMessage);
}

void CNavExDeviceLocationInput::responseLI_ValueCountGet(const CMostHandle &handle, const int &count, const int &state)
{
    CHBTrace trace(&responseValueCountGetTrace);
    int ok;
    CNavExValueCountFunction &function = m_device->valueCount();
    if (handle.session() != 0xffff) {
        long long key = handle.key();
        ok = function.setCount(key, count);
        if (ok)
            ok = function.setState(key, state);
        if (ok)
            function.endSession(key);
    } else {
        ok = function.setCount(count);
        if (ok)
            ok = function.setState(state);
        if (ok) {
            function.setTarget(handle.target());
            function.send();
        }
    }
    if (!ok)
        trace.info(responseValueCountGetErrorMessage);
}

void CNavExDeviceLocationInput::responseLI_ValueSpellGet(const CMostHandle &handle, const CHBString &spelling, const CHBString &characters, const int &count)
{
    CHBTrace trace(&responseValueSpellGetTrace);
    int ok;
    CNavExValueSpellFunction &function = m_device->valueSpell();
    if (handle.session() != 0xffff) {
        long long key = handle.key();
        ok = function.setSpelling(key, spelling);
        if (ok)
            ok = function.setCharacters(key, characters);
        if (ok)
            ok = function.setCount(key, count);
        if (ok)
            function.endSession(key);
    } else {
        ok = function.setSpelling(spelling);
        if (ok)
            ok = function.setCharacters(characters);
        if (ok)
            ok = function.setCount(count);
        if (ok) {
            function.setTarget(handle.target());
            function.send();
        }
    }
    if (!ok)
        trace.info(responseValueSpellGetErrorMessage);
}

void CNavExDeviceLocationInput::responseLI_TryBestMatchPlus(const CMostHandle &handle, const int &start, const int &count, const int &total, const int &type, const unsigned char &state, const CNavDataBuffer &matches)
{
    CHBTrace trace(&responseTryBestMatchPlusTrace);
    int ok;
    CNavExBestMatchPlusFunction &function = m_device->bestMatchPlus();
    if (handle.session() != 0xffff) {
        long long key = handle.key();
        ok = function.setStart(key, start);
        function.setCount(key, count);
        function.setTotal(key, total);
        function.setType(key, type);
        function.setState(key, state);
        if (ok)
            ok = function.setMatches(key, matches);
        if (ok)
            function.endSession(key);
    } else {
        ok = function.setStart(start);
        function.setCount(count);
        function.setTotal(total);
        function.setType(type);
        function.setState(state);
        if (ok)
            ok = function.setMatches(matches);
        if (ok) {
            function.setTarget(handle.target());
            function.send();
        }
    }
    if (!ok)
        trace.info(responseTryBestMatchPlusErrorMessage);
}

void CNavExDeviceLocationInput::responseLI_TryBestMatch(const CMostHandle &handle, const unsigned char &state, const CNavMatchedLocation &location, const CNavByteList &qualities)
{
    CHBTrace trace(&responseTryBestMatchTrace);
    m_buffer.reset(0);
    int ok = location.write(m_buffer);
    if (ok) {
        int size = qualities.size();
        int count = location.count();
        m_buffer.writeCount(size);
        unsigned char quality = 0;
        for (int i = 0; i < count; i++) {
            quality = 0;
            if (i < size)
                quality = qualities.at(i);
            m_buffer.writeByte(quality);
        }
    }
    if (ok) {
        CNavExBestMatchFunction &function = m_device->bestMatch();
        if (handle.isAcknowledged()) {
            long long key = handle.key();
            ok = function.setState(key, state);
            if (ok)
                ok = function.setLocation(key, m_buffer);
            if (ok)
                function.endSession(key);
        } else {
            ok = function.setState(state);
            if (ok)
                ok = function.setLocation(m_buffer);
            if (ok) {
                function.setTarget(handle.target());
                function.send();
            }
        }
    }
    if (!ok)
        trace.info(responseTryBestMatchPlusErrorMessage);
}

void CNavExDeviceLocationInput::unregisterClients()
{
    m_device->selectionCriteriaDescription().unregisterClient(&m_client);
    m_device->selectionCriteria().unregisterClient(&m_client);
    m_device->locationDescriptionTransform().unregisterClient(&m_client);
    m_device->valueCount().unregisterClient(&m_client);
    m_device->valueList().unregisterClient(&m_client);
    m_device->valueSpell().unregisterClient(&m_client);
    m_device->valueDetail().unregisterClient(&m_client);
    m_device->bestMatchPlus().unregisterClient(&m_client);
}

void CNavExDeviceLocationInput::responseSDS_TranslateList(int target, const CNavTextList &entries)
{
    CHBTrace trace(&responseTranslateListTrace);
    int ok = 0;
    m_buffer.reset(0);
    int count = entries.size();
    CHBString text;
    m_buffer.writeCount(count);
    for (int i = 0; i < count; i++) {
        text = entries.at(i);
        m_buffer.writeText(text);
    }
    CNavExSpeechTranslateListFunction &function = m_device->speechTranslateList();
    ok = function.setEntries(m_buffer);
    if (ok) {
        function.setTarget(target);
        function.send();
    } else {
        trace.info(responseTranslateListErrorMessage);
    }
}

void CNavExDeviceLocationInput::responseSDS_GetListInfo(int target, const CNavTextList &entries)
{
    CHBTrace trace(&responseGetListInfoTrace);
    int ok = 0;
    m_buffer.reset(0);
    int count = entries.size();
    CHBString text;
    m_buffer.writeCount(count);
    for (int i = 0; i < count; i++) {
        text = entries.at(i);
        m_buffer.writeText(text);
    }
    CNavExSpeechListInfoFunction &function = m_device->speechListInfo();
    ok = function.setEntries(m_buffer);
    if (ok) {
        function.setTarget(target);
        function.send();
    } else {
        trace.info(responseGetListInfoErrorMessage);
    }
}

void CNavExDeviceLocationInput::responseSDS_ListStatus(const int &state, const int &type, const int &start, int count, const CNavTextList &entries)
{
    CHBTrace trace(&responseListStatusTrace);
    int ok = 0;
    m_buffer.reset(0);
    CHBString text;
    int size = entries.size();
    m_buffer.writeCount(size);
    for (int i = 0; i < size; i++) {
        text = entries.at(i);
        m_buffer.writeText(text);
    }
    CNavExValueListStatusFunction &function = m_device->valueListStatus();
    ok = function.setEntries(m_buffer);
    if (ok) {
        function.setState(state);
        function.setType(type);
        function.setStart(start);
        function.setCount(count);
        function.send();
    } else {
        trace.info(responseGetListInfoErrorMessage);
    }
}
