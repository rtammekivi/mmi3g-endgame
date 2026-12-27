/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGSNavCtrl.h"

extern const CHBTraceInfo traceInfo __asm__("d_09d0f9c4");
extern const char getFileFormat[] __asm__("s_0984fe08");
extern const char getFileStatusFormat[] __asm__("s_0984ffcc");
extern const char typeScl[] __asm__("s_0984fe38");
extern const char formatPscl[] __asm__("s_0984fe3c");
extern const char formatOscl[] __asm__("s_0984fe44");
extern const char typeSct[] __asm__("s_0984fe4c");
extern const char formatPsct[] __asm__("s_0984fe50");
extern const char formatOsct[] __asm__("s_0984fe58");
extern const char queryFormat[] __asm__("s_0984fe60");
extern const char sortedQueryFormat[] __asm__("s_0984fe74");
extern const char setDestinationFormat[] __asm__("s_0984fec8");
extern const char lastDestinationQueryFormat[] __asm__("s_0984ff08");
extern const char entryFormat[] __asm__("s_09850428");
extern const char separator[] __asm__("s_09850430");
extern const char enterApplicationFormat[] __asm__("s_09850434");
extern const char emptyText[] __asm__("s_0984ff04");
extern const GSNavCallback applicationCallback __asm__("d_098501b8");

void CGSNavCtrl::requestSP_getFile(const CHBString &type, const int &id, const CHBString &spell, const CHBString &language,
    const CHBString &name, const CHBString &order)
{
    CHBTrace trace(&traceInfo);
    trace.info(getFileFormat, type.c_str(), id, spell.c_str(), language.c_str(), name.c_str(), order.c_str());
    m_statusCommand = m_preparedFileStatus.command();
    CHBString format;
    if ((type == typeScl && spell.length()) != 0) {
        if (spell.at(0) == 'P')
            format = formatPscl;
        else
            format = formatOscl;
    } else if ((type == typeSct && spell.length()) != 0) {
        if (spell.at(0) == 'P')
            format = formatPsct;
        else
            format = formatOsct;
    } else {
        format = type;
    }
    m_language = language;
    int token = createToken();
    m_file.command()->setId(token);
    CHBString path = m_lastDestinationsName + name;
    int count;
    if (order.isEmpty())
        count = m_query.format(queryFormat, language.c_str(), format.c_str(), path.c_str());
    else
        count = m_query.format(sortedQueryFormat, language.c_str(), format.c_str(), path.c_str(), order.c_str());
    if (count == 1)
        m_file.set(m_query, id);
    m_lastDestinationsState.enter(m_file.command()->id());
}

void CGSNavCtrl::requestSP_setDestination(const int &id, const CHBString &name, const unsigned short &type,
    const CHBString &fileName, const CHBString &language, const int &flags)
{
    CHBTrace trace(&traceInfo);
    trace.info(setDestinationFormat, id, name.c_str(), type, fileName.c_str(), language.c_str(), flags);
    int count = 1;
    m_query = emptyText;
    if (fileName.length()) {
        CHBString path = m_lastDestinationsName + fileName;
        count = m_query.format(lastDestinationQueryFormat, m_language.c_str(), path.c_str());
    }
    int token = createToken();
    m_setDestination.command()->setId(token);
    if (count == 1)
        m_setDestination.set(type, m_query, id, name, flags);
    m_setDestinationState.enter();
}

void CGSNavCtrl::requestSP_enterApplication(const CNavLocation &location, const int &application)
{
    CHBTrace trace(&traceInfo);
    CHBString text;
    for (int i = 0; i < location.size(); i++) {
        CHBString entry;
        entry.format(entryFormat, location.at(i).getCriterion(), location.at(i).getValue().c_str());
        if (i > 0)
            text.append(separator);
        text.append(entry);
    }
    trace.info(enterApplicationFormat, text.c_str(), application);
    CNavLocation target(location);
    m_applicationState.enterApplication(target, application);
}

void CGSNavCtrl::requestSP_getApplicationName(const CHBString &name)
{
    m_applicationCallback = applicationCallback;
    int token = createToken();
    m_applicationName.command()->setId(token);
    createApplicationName(name);
}

void CGSNavCtrl::requestSP_getFileStatus(const int &type)
{
    CHBTrace trace(&traceInfo);
    trace.info(getFileStatusFormat, type);
    m_statusType = type;
    int token = createToken();
    m_fileStatusState.setRequest(token);
    CNavCommand *command = m_statusCommand;
    if (type)
        m_fileStatusState.enterGetFileStatus(command);
    else
        responseSP_getFileStatusResult(command);
}
