/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN14CNavByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN14CNavByteReaderD1Ev=0x08df0cec _ZN11CMostHandleC1Ev=0x08defd08 _ZN11CMostHandleD1Ev=0x08defd54 _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN18CNavSegmentIdValueC1Ev=0x081b030c _ZN18CNavSegmentIdValueD1Ev=0x081b0388 _ZN20CNavDeviationRequestC1Ev=0x08e3ddb4 _ZN20CNavDeviationRequestD1Ev=0x08e3ddd0 _ZN17CNavDeviationListC1Ev=0x08e3ecec _ZN17CNavDeviationListD1Ev=0x08e3ed6c hbEmptyString=0x09a31390 _ZN31CNavExLogdevLocationInputClientC1Ev=0x08e2f400 _ZTV25CNavExLogdevLocationInput=0x09867ce0 _ZN25CNavExLogdevLocationInputC1Ei=0x08e2f578 */
#include "CNavExLogdevLocationInput.h"

extern const CHBTraceInfo requestSelectionCriteriaDescriptionStartTrace __asm__("d_09d10f54");
extern const char requestSelectionCriteriaDescriptionStartErrorMessage[] __asm__("s_09867d88");
extern const CHBTraceInfo requestLocationDescriptionTransformStartTrace __asm__("d_09d10f48");
extern const char requestLocationDescriptionTransformStartErrorMessage[] __asm__("s_09867dd8");
extern const CHBTraceInfo requestValueCountGetStartTrace __asm__("d_09d10f3c");
extern const char requestValueCountGetStartErrorMessage[] __asm__("s_09867e28");
extern const CHBTraceInfo requestValueListGetStartTrace __asm__("d_09d10f30");
extern const char requestValueListGetStartErrorMessage[] __asm__("s_09867e68");
extern const CHBTraceInfo requestValueSpellGetStartTrace __asm__("d_09d10f24");
extern const char requestValueSpellGetStartErrorMessage[] __asm__("s_09867ea8");
extern const CHBTraceInfo requestValueDetailGetStartTrace __asm__("d_09d10f18");
extern const char requestValueDetailGetStartErrorMessage[] __asm__("s_09867ee8");
extern const CHBTraceInfo requestTryBestMatchStartTrace __asm__("d_09d10f0c");
extern const char requestTryBestMatchStartErrorMessage[] __asm__("s_09867f28");
extern const CHBTraceInfo requestTryBestMatchPlusStartTrace __asm__("d_09d10f00");
extern const char requestTryBestMatchPlusStartErrorMessage[] __asm__("s_09867f68");
extern const CHBTraceInfo requestPrepareListTrace __asm__("d_09d10ef4");
extern const char requestPrepareListErrorMessage[] __asm__("s_09867fac");
extern const CHBTraceInfo requestGetListInfoTrace __asm__("d_09d10ee8");
extern const char requestGetListInfoErrorMessage[] __asm__("s_09867fe8");
extern const CHBTraceInfo requestTranslateListTrace __asm__("d_09d10edc");
extern const char requestTranslateListErrorMessage[] __asm__("s_09868130");
extern const CHBTraceInfo responseSelectionCriteriaTrace __asm__("d_09d10ed0");
extern const char responseSelectionCriteriaErrorMessage[] __asm__("s_09868024");
extern const CHBTraceInfo responseLocationDescriptionTransformResultTrace __asm__("d_09d10ec4");
extern const char responseLocationDescriptionTransformResultErrorMessage[] __asm__("s_09868064");
extern const CHBTraceInfo responseValueCountGetTrace __asm__("d_09d10eb8");
extern const CHBTraceInfo responseValueSpellGetTrace __asm__("d_09d10ea0");
extern const CHBTraceInfo responseValueDetailGetTrace __asm__("d_09d10e94");
extern const char responseValueDetailGetErrorMessage[] __asm__("s_098680b4");
extern const CHBTraceInfo responseTryBestMatchPlusTrace __asm__("d_09d10e7c");
extern const char responseTryBestMatchPlusErrorMessage[] __asm__("s_098680f0");
extern const CHBTraceInfo responseTranslateListTrace __asm__("d_09d10e58");
extern const char responseTranslateListErrorMessage[] __asm__("s_0986816c");
extern const CHBTraceInfo responseGetListInfoTrace __asm__("d_09d10e64");
extern const char responseGetListInfoErrorMessage[] __asm__("s_098681a8");
extern const CHBTraceInfo getValueListGetStatusTrace __asm__("d_09d10e70");
extern const char getValueListGetStatusErrorMessage[] __asm__("s_098681e4");
extern const CHBTraceInfo responseTryBestMatchTrace __asm__("d_09d10e88");
extern const char responseTryBestMatchMessage0[] __asm__("s_09868220");
extern const char responseTryBestMatchMessage1[] __asm__("s_0986827c");
extern const char responseTryBestMatchMessage2[] __asm__("s_098682d8");
extern const CHBTraceInfo responseValueListGetTrace __asm__("d_09d10eac");
extern const char responseValueListGetErrorMessage[] __asm__("s_09868314");

CNavExLogdevLocationInput::CNavExLogdevLocationInput(int instance)
    : m_instance(instance), m_device(CNavExLogicalDevice::create(instance, &m_client, 0)), m_buffer(2048), m_session(-1)
{
    registerClients();
}

int CNavExLogdevLocationInput::requestLI_SelectionCriteriaDescriptionStart(const CNavWritable &criteria)
{
    CHBTrace trace(&requestSelectionCriteriaDescriptionStartTrace);
    m_session = -1;
    CNavDataBuffer buffer(1024);
    buffer.reset(0);
    bool ok = false;
    if (criteria.write(buffer)) {
        CNavExSelectionCriteriaLogdevFunction &function = m_device->selectionCriteria();
        unsigned session = function.createSession();
        m_client.setSession(session);
        if (function.setCriteria(session, buffer)) {
            function.sendAck(session);
            m_session = session;
            ok = true;
        } else {
            function.removeSession(session);
        }
    }
    if (!ok)
        trace.info(requestSelectionCriteriaDescriptionStartErrorMessage);
    return m_session;
}

int CNavExLogdevLocationInput::requestLI_LocationDescriptionTransformStart(const CNavWritable &criteria)
{
    CHBTrace trace(&requestLocationDescriptionTransformStartTrace);
    m_session = -1;
    CNavDataBuffer buffer(1024);
    buffer.reset(0);
    bool ok = false;
    if (criteria.write(buffer)) {
        CNavExLocationDescriptionTransformLogdevFunction &function = m_device->locationDescriptionTransform();
        unsigned session = function.createSession();
        m_client.setSession(session);
        if (function.setCriteria(session, buffer)) {
            function.sendAck(session);
            m_session = session;
            ok = true;
        } else {
            function.removeSession(session);
        }
    }
    if (!ok)
        trace.info(requestLocationDescriptionTransformStartErrorMessage);
    return m_session;
}

int CNavExLogdevLocationInput::requestLI_ValueCountGetStart(const CNavWritable &criteria, const int &type)
{
    CHBTrace trace(&requestValueCountGetStartTrace);
    m_session = -1;
    CNavDataBuffer buffer(1024);
    buffer.reset(0);
    int ok = criteria.write(buffer);
    buffer.writeInt(type);
    if (ok) {
        CNavExValueCountLogdevFunction &function = m_device->valueCount();
        unsigned session = function.createSession();
        m_client.setSession(session);
        ok = function.setCriteria(session, buffer);
        if (ok) {
            function.sendAck(session);
            m_session = session;
            ok = 1;
        } else {
            function.removeSession(session);
        }
    }
    if (!ok)
        trace.info(requestValueCountGetStartErrorMessage);
    return m_session;
}

int CNavExLogdevLocationInput::requestLI_ValueListGetStart(const CNavWritable &criteria, const int &start, const unsigned char &count, const unsigned char &mode)
{
    CHBTrace trace(&requestValueListGetStartTrace);
    m_session = -1;
    CNavDataBuffer buffer(1024);
    buffer.reset(0);
    int ok = criteria.write(buffer);
    buffer.writeInt(start);
    buffer.writeByte(count);
    buffer.writeByte(mode);
    if (ok) {
        CNavExValueListLogdevFunction &function = m_device->valueList();
        unsigned session = function.createSession();
        m_client.setSession(session);
        ok = function.setCriteria(session, buffer);
        if (ok) {
            function.sendAck(session);
            m_session = session;
            ok = 1;
        } else {
            function.removeSession(session);
        }
    }
    if (!ok)
        trace.info(requestValueListGetStartErrorMessage);
    return m_session;
}

int CNavExLogdevLocationInput::requestLI_ValueSpellGetStart(const CNavWritable &criteria)
{
    CHBTrace trace(&requestValueSpellGetStartTrace);
    m_session = -1;
    CNavDataBuffer buffer(1024);
    buffer.reset(0);
    bool ok = false;
    if (criteria.write(buffer)) {
        CNavExValueSpellLogdevFunction &function = m_device->valueSpell();
        unsigned session = function.createSession();
        m_client.setSession(session);
        if (function.setCriteria(session, buffer)) {
            function.sendAck(session);
            m_session = session;
            ok = true;
        } else {
            function.removeSession(session);
        }
    }
    if (!ok)
        trace.info(requestValueSpellGetStartErrorMessage);
    return m_session;
}

int CNavExLogdevLocationInput::requestLI_ValueDetailGetStart(const CNavWritable &criteria)
{
    CHBTrace trace(&requestValueDetailGetStartTrace);
    m_session = -1;
    CNavDataBuffer buffer(1024);
    buffer.reset(0);
    bool ok = false;
    if (criteria.write(buffer)) {
        CNavExValueDetailLogdevFunction &function = m_device->valueDetail();
        unsigned session = function.createSession();
        m_client.setSession(session);
        if (function.setCriteria(session, buffer)) {
            function.sendAck(session);
            m_session = session;
            ok = true;
        } else {
            function.removeSession(session);
        }
    }
    if (!ok)
        trace.info(requestValueDetailGetStartErrorMessage);
    return m_session;
}

int CNavExLogdevLocationInput::requestLI_TryBestMatchStart(const unsigned char &mode, const CNavWritable &criteria)
{
    CHBTrace trace(&requestTryBestMatchStartTrace);
    m_session = -1;
    CNavDataBuffer buffer(1024);
    buffer.reset(0);
    int ok = criteria.write(buffer);
    if (ok) {
        CNavExBestMatchLogdevFunction &function = m_device->bestMatch();
        unsigned session = function.createSession();
        m_client.setSession(session);
        ok = function.setMode(session, mode);
        if (ok)
            ok = function.setCriteria(session, buffer);
        if (ok) {
            function.sendAck(session);
            m_session = session;
            ok = true;
        } else {
            function.removeSession(session);
        }
    }
    if (!ok)
        trace.info(requestTryBestMatchStartErrorMessage);
    return m_session;
}

int CNavExLogdevLocationInput::requestLI_TryBestMatchPlusStart(int start, int count, int total, unsigned char mode, unsigned char sorting, int flags, const CNavWritable &criteria)
{
    CHBTrace trace(&requestTryBestMatchPlusStartTrace);
    m_session = -1;
    CNavDataBuffer buffer(1024);
    buffer.reset(0);
    int ok = criteria.write(buffer);
    if (ok) {
        CNavExBestMatchPlusLogdevFunction &function = m_device->bestMatchPlus();
        unsigned session = function.createSession();
        m_client.setSession(session);
        ok = function.setStart(session, start);
        function.setCount(session, count);
        function.setTotal(session, total);
        function.setMode(session, mode);
        function.setSorting(session, sorting);
        function.setFlags(session, flags);
        if (ok)
            ok = function.setCriteria(session, buffer);
        if (ok) {
            function.sendAck(session);
            m_session = session;
            ok = true;
        } else {
            function.removeSession(session);
        }
    }
    if (!ok)
        trace.info(requestTryBestMatchPlusStartErrorMessage);
    return m_session;
}

void CNavExLogdevLocationInput::requestSDS_PrepareList(const CNavWritable &criteria, const CHBString &name)
{
    CHBTrace trace(&requestPrepareListTrace);
    m_session = -1;
    CNavDataBuffer buffer(1024);
    buffer.reset(0);
    int ok = criteria.write(buffer);
    if (ok) {
        buffer.writeText(name);
        CNavExSpeechPrepareListLogdevFunction &function = m_device->speechPrepareList();
        m_client.clearSession();
        ok = function.setCriteria(buffer);
        if (ok) {
            function.prepare();
            function.sendRequest();
            m_session = 0;
        }
    }
    if (!ok)
        trace.info(requestPrepareListErrorMessage);
}

void CNavExLogdevLocationInput::requestSDS_GetListInfo(const CNavWritable &criteria, const CHBString &name, const CHBString &language)
{
    CHBTrace trace(&requestGetListInfoTrace);
    m_session = -1;
    CNavDataBuffer buffer(1024);
    buffer.reset(0);
    int ok = criteria.write(buffer);
    if (ok) {
        buffer.writeText(name);
        buffer.writeText(language);
        CNavExSpeechListInfoLogdevFunction &function = m_device->speechListInfo();
        m_client.clearSession();
        ok = function.setCriteria(buffer);
        if (ok) {
            function.prepare();
            function.sendRequest();
            m_session = 0;
        }
    }
    if (!ok)
        trace.info(requestGetListInfoErrorMessage);
}

void CNavExLogdevLocationInput::requestSDS_TranslateList(const CNavTextList &entries, const CHBString &name, const CHBString &fromLanguage, const CHBString &toLanguage)
{
    CHBTrace trace(&requestTranslateListTrace);
    m_session = -1;
    int count = entries.size();
    int ok = count >= 1 && count <= 4094;
    if (ok) {
        CNavDataBuffer buffer(1024);
        buffer.reset(0);
        buffer.writeCount(count);
        for (int i = 0; i < count; i++)
            buffer.writeText(entries.at(i));
        buffer.writeText(name);
        buffer.writeText(fromLanguage);
        buffer.writeText(toLanguage);
        CNavExSpeechTranslateListLogdevFunction &function = m_device->speechTranslateList();
        m_client.clearSession();
        ok = function.setEntries(buffer);
        if (ok) {
            function.prepare();
            function.sendRequest();
            m_session = 0;
        }
    }
    if (!ok)
        trace.info(requestTranslateListErrorMessage);
}

void CNavExLogdevLocationInput::responseLI_SelectionCriteriaDescription(int session, CHBString &description, int isLast)
{
    unsigned id = (unsigned short)session;
    CNavExSelectionCriteriaDescriptionLogdevFunction &function = m_device->selectionCriteriaDescription();
    description = function.description(id);
    if (isLast)
        function.removeSession(id);
}

int CNavExLogdevLocationInput::responseLI_SelectionCriteria(int session, CNavLocationCriteria &criteria, int isLast)
{
    CHBTrace trace(&responseSelectionCriteriaTrace);
    unsigned id = (unsigned short)session;
    CNavExSelectionCriteriaLogdevFunction &function = m_device->selectionCriteria();
    int ok = criteria.parseSelection(function.criteria(id));
    if (isLast)
        function.removeSession(id);
    if (!ok)
        trace.info(responseSelectionCriteriaErrorMessage);
    return ok;
}

int CNavExLogdevLocationInput::responseLI_LocationDescriptionTransformResult(int session, CNavLocationCriteria &criteria, int isLast)
{
    CHBTrace trace(&responseLocationDescriptionTransformResultTrace);
    unsigned id = (unsigned short)session;
    CNavExLocationDescriptionTransformLogdevFunction &function = m_device->locationDescriptionTransform();
    int ok = criteria.parse(function.criteria(id));
    if (isLast)
        function.removeSession(id);
    if (!ok)
        trace.info(responseLocationDescriptionTransformResultErrorMessage);
    return ok;
}

int CNavExLogdevLocationInput::responseLI_ValueCountGet(int session, int &count, int &state, int isLast)
{
    CHBTrace trace(&responseValueCountGetTrace);
    unsigned id = (unsigned short)session;
    CNavExValueCountLogdevFunction &function = m_device->valueCount();
    count = 0;
    state = 0;
    count = function.count(id);
    state = function.state(id);
    if (isLast)
        function.removeSession(id);
    return 1;
}

int CNavExLogdevLocationInput::responseLI_ValueSpellGet(int session, CHBString &spelling, CHBString &characters, int &count, int isLast)
{
    CHBTrace trace(&responseValueSpellGetTrace);
    unsigned id = (unsigned short)session;
    CNavExValueSpellLogdevFunction &function = m_device->valueSpell();
    spelling = function.spelling(id);
    characters = function.characters(id);
    count = function.count(id);
    if (isLast)
        function.removeSession(id);
    return 1;
}

int CNavExLogdevLocationInput::responseLI_ValueDetailGet(int session, CNavLocationCriteria &detail, int isLast)
{
    int ok = 0;
    CHBTrace trace(&responseValueDetailGetTrace);
    unsigned id = (unsigned short)session;
    CNavExValueDetailLogdevFunction &function = m_device->valueDetail();
    const CMostPayload &payload = function.detail(id);
    {
        CNavByteReader reader(payload);
        int count = 0;
        reader.readInt(count);
        if (count == 1) {
            unsigned char type = 0;
            reader.readByte(type);
            if (type == 19)
                ok = detail.parse(payload);
        }
        if (isLast)
            function.removeSession(id);
    }
    if (!ok)
        trace.info(responseValueDetailGetErrorMessage);
    return ok;
}

int CNavExLogdevLocationInput::responseLI_TryBestMatchPlus(int session, int &start, int &count, int &total, int &type, unsigned char &state, CNavMatchList &matches, int isLast)
{
    CHBTrace trace(&responseTryBestMatchPlusTrace);
    unsigned id = (unsigned short)session;
    CNavExBestMatchPlusLogdevFunction &function = m_device->bestMatchPlus();
    start = function.start(id);
    count = function.count(id);
    total = function.total(id);
    type = function.type(id);
    state = function.state(id);
    matches.clear();
    int ok = matches.parse(function.matches(id));
    if (isLast)
        function.removeSession(id);
    if (!ok) {
        matches.clear();
        trace.info(responseTryBestMatchPlusErrorMessage);
    }
    return ok;
}

bool CNavExLogdevLocationInput::responseSDS_TranslateList(CNavTextList &entries)
{
    CHBTrace trace(&responseTranslateListTrace);
    bool ok = false;
    entries.resize(0, CHBString());
    CNavExSpeechTranslateListLogdevFunction &function = m_device->speechTranslateList();
    {
        CMostPayload payload = function.result().payload();
        CNavByteReader reader(payload);
        CHBString text;
        int count = 0;
        reader.readInt(count);
        for (int i = 0; !reader.hasError() && i < count; i++) {
            reader.readText(1024, text);
            entries.append(text);
        }
        if (!reader.hasError())
            ok = true;
    }
    if (!ok)
        trace.info(responseTranslateListErrorMessage);
    return ok;
}

bool CNavExLogdevLocationInput::responseSDS_GetListInfo(CNavTextList &entries)
{
    bool ok = false;
    CHBTrace trace(&responseGetListInfoTrace);
    entries.resize(0, CHBString());
    CNavExSpeechListInfoLogdevFunction &function = m_device->speechListInfo();
    {
        CNavByteReader reader(function.result().payload());
        CHBString text;
        int count = 0;
        reader.readInt(count);
        for (int i = 0; !reader.hasError() && i < count; i++) {
            reader.readText(1024, text);
            entries.append(text);
        }
        if (!reader.hasError())
            ok = true;
    }
    if (!ok)
        trace.info(responseGetListInfoErrorMessage);
    return ok;
}

bool CNavExLogdevLocationInput::getLI_ValueListGetStatus(int &state, int &type, int &start, int &count, CNavTextList &entries)
{
    bool ok = false;
    CHBTrace trace(&getValueListGetStatusTrace);
    CNavExValueListStatusLogdevFunction &function = m_device->valueListStatus();
    state = function.state().longValue();
    type = function.type().longValue();
    start = function.start().longValue();
    count = function.count().longValue();
    entries.clear();
    {
        CNavByteReader reader(function.entries().payload());
        int size = 0;
        CHBString text;
        reader.readInt(size);
        for (int i = 0; !reader.hasError() && i < size; i++) {
            reader.readText(1024, text);
            entries.append(text);
        }
        if (!reader.hasError())
            ok = true;
    }
    if (!ok)
        trace.info(getValueListGetStatusErrorMessage);
    return ok;
}

int CNavExLogdevLocationInput::responseLI_TryBestMatch(int session, unsigned char &state, CNavMatchedLocation &location, CNavByteList &qualities, int isLast)
{
    int ok = 0;
    CHBTrace trace(&responseTryBestMatchTrace);
    unsigned id = (unsigned short)session;
    CNavExBestMatchLogdevFunction &function = m_device->bestMatch();
    state = function.state(id);
    qualities.resize(0, 0);
    const CMostPayload &payload = function.location(id);
    ok = location.parse(payload);
    if (ok) {
        CNavByteReader reader(payload);
        int count = 0;
        reader.readInt(count);
        if (location.count() < count) {
            trace.info(responseTryBestMatchMessage0);
            count = location.count();
        }
        for (int i = 0; i < count; i++) {
            unsigned char quality;
            reader.readByte(quality);
            qualities.append(quality);
        }
        if (count != qualities.size()) {
            trace.info(responseTryBestMatchMessage1, count, qualities.size());
            ok = 0;
        }
    }
    if (isLast)
        function.removeSession(id);
    if (!ok) {
        location.clear();
        qualities.resize(0, 0);
        trace.info(responseTryBestMatchMessage2);
    }
    return ok;
}

bool CNavExLogdevLocationInput::responseLI_ValueListGet(int session, unsigned char &state, int &start, CNavTextList &values, CNavByteList &options, int isLast)
{
    CHBTrace trace(&responseValueListGetTrace);
    bool ok = false;
    unsigned id = (unsigned short)session;
    CNavExValueListLogdevFunction &function = m_device->valueList();
    state = function.state(id);
    start = function.start(id);
    values.resize(0, CHBString());
    options.resize(0, 0);
    {
        CNavByteReader reader(function.values(id));
        CHBString text;
        unsigned char option = 0;
        int count = 0;
        reader.readInt(count);
        for (int i = 0; !reader.hasError() && i < count; i++) {
            reader.readText(1024, text);
            reader.readByte(option);
            values.append(text);
            options.append(option);
        }
        if (!reader.hasError())
            ok = true;
        if (isLast)
            function.removeSession(id);
    }
    if (!ok)
        trace.info(responseValueListGetErrorMessage);
    return ok;
}
