/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CSPHNavSDSCtrl.h"

template <class T> static inline void setValue(T &field, const T &value)
{
    field = value;
}

struct SSGNavSdsParameters {
    char m_pad0[64];
    int m_criterion;
    CHBString m_inputType;
    CHBString m_fileType;
    CHBString m_language;
    CHBString m_fileName;
    CHBString m_format;
    CHBString m_destination;
    unsigned short m_level;
    CHBString m_columns;
    int m_flags;
    char m_pad104[32];
    int m_attributeCriterion;
    CHBString m_attribute;
    unsigned char m_attributeLevel;
    int m_selectCriterion;
    CHBString m_selection;
    CHBString m_prefix;
};

class CSGNavSdsRequest {
public:
    SSGNavSdsParameters &parameters() { return m_parameters; }

private:
    char m_pad0[52];

public:
    int m_id;

private:
    SSGNavSdsParameters m_parameters;
};

int CSGNavSdsProxy::requestFileInfo(CSGNavSdsEventListener *listener, const int &criterion, const CHBString &inputType)
{
    track(0x80000005, ++m_requestId, listener);
    CSGNavSdsRequest *request = createRequest(9);
    SSGNavSdsParameters &parameters = request->parameters();
    parameters.m_criterion = criterion;
    parameters.m_inputType = inputType;
    request->m_id = m_requestId;
    send(request);
    return m_requestId;
}

int CSGNavSdsProxy::requestFileGet(CSGNavSdsEventListener *listener, const CHBString &fileType, const int &criterion, const CHBString &inputType,
                                   const CHBString &language, const CHBString &fileName, const CHBString &format)
{
    track(0x80000009, ++m_requestId, listener);
    CSGNavSdsRequest *request = createRequest(3);
    SSGNavSdsParameters &parameters = request->parameters();
    parameters.m_fileType = fileType;
    parameters.m_criterion = criterion;
    parameters.m_inputType = inputType;
    parameters.m_language = language;
    parameters.m_fileName = fileName;
    parameters.m_format = format;
    request->m_id = m_requestId;
    send(request);
    return m_requestId;
}

int CSGNavSdsProxy::requestSetDestination(CSGNavSdsEventListener *listener, const int &criterion, const CHBString &value, unsigned short level,
                                          const CHBString &fileName, const CHBString &columns, int flags)
{
    track(0x80000003, ++m_requestId, listener);
    CSGNavSdsRequest *request = createRequest(4);
    SSGNavSdsParameters &parameters = request->parameters();
    parameters.m_criterion = criterion;
    parameters.m_destination = value;
    setValue(parameters.m_level, level);
    parameters.m_fileName = fileName;
    parameters.m_columns = columns;
    parameters.m_flags = flags;
    request->m_id = m_requestId;
    send(request);
    return m_requestId;
}

int CSGNavSdsProxy::requestCountryContent(CSGNavSdsEventListener *listener, const int &criterion, const CHBString &country)
{
    track(0x80000002, ++m_requestId, listener);
    CSGNavSdsRequest *request = createRequest(5);
    SSGNavSdsParameters &parameters = request->parameters();
    parameters.m_criterion = criterion;
    parameters.m_language = country;
    request->m_id = m_requestId;
    send(request);
    return m_requestId;
}

int CSGNavSdsProxy::requestSetPoiAttribute(CSGNavSdsEventListener *listener, const int &criterion, const CHBString &value, unsigned char level)
{
    track(0x80000006, ++m_requestId, listener);
    CSGNavSdsRequest *request = createRequest(10);
    SSGNavSdsParameters &parameters = request->parameters();
    parameters.m_attributeCriterion = criterion;
    parameters.m_attribute = value;
    setValue(parameters.m_attributeLevel, level);
    request->m_id = m_requestId;
    send(request);
    return m_requestId;
}

void CSGNavSdsProxy::requestSelectCriterion(const int &criterion, const CHBString &value)
{
    CSGNavSdsRequest *request = createRequest(21);
    SSGNavSdsParameters &parameters = request->parameters();
    parameters.m_selectCriterion = criterion;
    parameters.m_selection = value;
    send(request);
}

void CSGNavSdsProxy::requestValueList(const int &criterion, const CHBString &prefix)
{
    CSGNavSdsRequest *request = createRequest(20);
    SSGNavSdsParameters &parameters = request->parameters();
    parameters.m_attributeCriterion = criterion;
    parameters.m_prefix = prefix;
    send(request);
}
