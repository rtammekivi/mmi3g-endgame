/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: fopen=0x0804b778 fclose=0x0804b98c fwrite=0x0804c5e8 strlen=0x0804cc08 _ZN14CNavStringListC1ERKS_=0x0806c508 _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN19CGSNavParameterListC1Ev=0x0868ada4 _ZN19CGSNavParameterListD1Ev=0x0868a6d4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGSNavFile.h"

struct FILE;
extern "C" {
FILE *fopen(const char *name, const char *mode);
unsigned fwrite(const void *data, unsigned size, unsigned count, FILE *file);
int fclose(FILE *file);
unsigned strlen(const char *text);
}

extern const CHBTraceInfo traceInfo __asm__("d_09d0f9e8");
extern const CHBTraceInfo requestTraceInfo __asm__("d_09d0f9f4");
extern const char emptyText[] __asm__("s_09850b00");
extern const char infoRequest[] __asm__("s_09850b1c");
extern const char getFileInfoFormat[] __asm__("s_09850b28");
extern const char fullInfoRequest[] __asm__("s_09850b38");
extern const char nameSeparator[] __asm__("s_09850b48");
extern const char valueSeparator[] __asm__("s_09850b4c");
extern const char writeMode[] __asm__("s_09850b8c");
extern const char headerFormat[] __asm__("s_09850b90");
extern const char orthographyColumn[] __asm__("s_09850ba8");
extern const char phoneticsColumn[] __asm__("s_09850bb8");
extern const char idColumn[] __asm__("s_09850bc8");
extern const char moreColumn[] __asm__("s_09850bdc");
extern const char directionColumn[] __asm__("s_09850bf0");
extern const char distanceColumn[] __asm__("s_09850c08");
extern const char quote[] __asm__("s_09850c20");
extern const char idStart[] __asm__("s_09850c24");
extern const char idFormat[] __asm__("s_09850c2c");
extern const char lineEnd[] __asm__("s_09850c34");
extern const char writeFormat[] __asm__("s_09850c40");
extern const char createdFormat[] __asm__("s_09850c54");
extern const char getFileFormat[] __asm__("s_09850c64");
extern const char locationFormat[] __asm__("s_09850c70");

static inline bool isListCriterion(unsigned criterion)
{
    return criterion == NAV_LD_CRITERION || criterion == NAV_LD_VALUE;
}

void CGSNavFile::responseValueList()
{
    CHBTrace trace(&traceInfo);
    if (!m_proxy)
        return;
    int state;
    m_values = m_proxy->getLI_Data(state);
    if (state == NAV_STATE_VALID) {
        if (m_observer)
            m_observer->updateValues(m_values, m_ids);
        CHBString filter(emptyText);
        CHBString request(infoRequest);
        m_proxy->requestLocationTexts(m_events.listener(0x8000000e), *m_request, request, filter);
    }
}

void CGSNavFile::getFileInfo(unsigned criterion)
{
    CHBTrace trace(&requestTraceInfo);
    if (!isListCriterion(criterion)) {
        m_isLocationSet.set(1);
        m_locationInfo.set(m_currentLocation.location(), criterion);
        m_townLocation = *m_location.location();
        m_request = &m_townLocation;
    } else {
        m_isLocationSet.set(0);
        m_streetLocation = *m_currentLocation.location();
        m_request = &m_streetLocation;
    }
    CHBString value(emptyText);
    m_criterion = criterion;
    m_request->set(criterion, value);
    trace.info(getFileInfoFormat, m_request->toString().c_str());
    if (m_criterion == NAV_LD_CRITERION && m_proxy) {
        CHBString anchor;
        m_proxy->requestLocationQuery(m_events.listener(0x80000000), *m_request, 1, 0, 0, 0, anchor, 20);
    } else if (m_proxy) {
        CHBString filter(emptyText);
        CHBString request(fullInfoRequest);
        m_proxy->requestLocationTexts(m_events.listener(0x8000000e), *m_request, request, filter);
    }
    m_isLoading = 1;
}

void CGSNavFile::splitNames(const CHBString &text, CNavStringList &names)
{
    CHBStringIterator start = text.find(nameSeparator);
    ++start;
    CHBString rest = text.mid(start);
    CHBStringIterator end = rest.find(valueSeparator);
    while (end != rest.end()) {
        CHBString name = rest.left(end);
        names.append(name);
        end++;
        rest = rest.mid(end);
        end = rest.find(valueSeparator);
    }
    names.append(rest);
}

void CGSNavFile::createFile(const CHBString &description)
{
    CHBTrace trace(&traceInfo);
    CGSNavParameterList parameters;
    parseParameters(this, description, parameters);
    CHBString line(emptyText);
    FILE *file = fopen(parameters[2].m_text.c_str(), writeMode);
    if (file) {
        line.format(headerFormat, parameters[0].m_text.c_str());
        line.append(orthographyColumn);
        line.append(phoneticsColumn);
        line.append(idColumn);
        line.append(moreColumn);
        line.append(directionColumn);
        line.append(distanceColumn);
        fwrite(line.c_str(), strlen(line.c_str()), 1, file);
        for (int i = 0; i < m_values.count(); i++) {
            line = quote;
            line.append(m_values.at(i).m_name.c_str());
            line.append(idStart);
            CHBString item;
            item.format(idFormat, m_values.at(i).m_name.c_str(), m_values.at(i).m_criterion);
            line.append(item);
            line.append(lineEnd);
            trace.info(writeFormat, line.c_str());
            fwrite(line.c_str(), strlen(line.c_str()), 1, file);
        }
        fclose(file);
    }
    m_path = parameters[2].m_text.c_str();
    trace.info(createdFormat, m_path.c_str());
    m_preparedPath.set(m_path);
}

void CGSNavFile::getFile(const CHBString &description, unsigned criterion)
{
    CHBTrace trace(&requestTraceInfo);
    if (!isListCriterion(criterion)) {
        m_isLocationSet.set(1);
        m_locationInfo.set(m_currentLocation.location(), criterion);
        m_townLocation = *m_location.location();
        m_request = &m_townLocation;
    } else if (criterion == NAV_LD_CRITERION) {
        createFile(description);
        return;
    } else {
        m_isLocationSet.set(0);
        m_streetLocation = *m_currentLocation.location();
        m_request = &m_streetLocation;
    }
    CHBString value(emptyText);
    m_request->set(criterion, value);
    trace.info(getFileFormat, description.c_str());
    trace.info(locationFormat, m_request->toString().c_str());
    m_path = emptyText;
    if (m_proxy)
        m_proxy->requestLI_GetSpeakableContent(m_events.listener(0x80000006), *m_request, description);
    m_isLoading = 1;
}
