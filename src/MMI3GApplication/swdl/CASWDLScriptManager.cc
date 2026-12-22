/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN10CSwdlCrc32C1Ei=0x08c7cd80 _ZN10CSwdlCrc32D1Ev=0x08c7cdc0 _ZN11CSwdlScriptC1Ev=0x08638d84 _ZN11CSwdlScriptD1Ev=0x08638e04 _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN16CSwdlArrayHolderC1EPci=0x0860aac4 _ZN16CSwdlArrayHolderD1Ev=0x0860cae4 _ZN18CAGetFFSDataTargetC1Ev=0x086e6200 _ZN18CAGetFFSDataTargetD1Ev=0x086e6554 _ZN20CAWriteFFSDataTargetC1Ev=0x086e4808 _ZN20CAWriteFFSDataTargetD1Ev=0x086e5bfc _ZN7CHBListI11CSwdlScriptE5clearEv=0x08639d80 _ZN7CHBListI11CSwdlScriptE6appendERKS0_=0x08639f24 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListI9CHBStringEC1Ev=0x080642b0 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZNK7CHBListI11CSwdlScriptEixEi=0x086398e0 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 _Znaj=0x0807e760 */
#include "CASWDLScriptManager.h"

extern const CHBTraceInfo traceScript __asm__("d_09ce34f8");
extern const char sTmpSWDLScriptResult[] __asm__("s_095aef44");
extern const char sSkipCRC[] __asm__("s_095aef5c");
extern const char sSkipScriptCRC[] __asm__("s_095aef64");
extern const char sScriptCRCIsSkipped[] __asm__("s_095aef74");
extern const char sScriptCRC0xVs0x[] __asm__("s_095aef8c");
extern const char sSourceFile[] __asm__("s_095aef2c");
extern const char sSectionStart[] __asm__("s_095aefa8");
extern const char sSectionEnd[] __asm__("s_095aefac");
extern const char sScriptPre[] __asm__("s_095aefb0");
extern const char sScriptPost[] __asm__("s_095aefbc");
extern const char sScriptPreName[] __asm__("s_095aefc8");
extern const char sScriptPostName[] __asm__("s_095aefd8");
extern const char sScriptPreCRC[] __asm__("s_095aefe8");
extern const char sScriptPostCRC[] __asm__("s_095aeff8");
extern const char sScriptPreMaxTime[] __asm__("s_095af008");
extern const char sScriptPostMaxTime[] __asm__("s_095af01c");
extern const char sScriptEmptyStringFor[] __asm__("s_095af030");
extern const char sCurrentDirectory[] __asm__("s_095af060");
extern const char sSlash[] __asm__("s_095af064");
extern const char sHexFormat[] __asm__("s_095af068");
extern const char sDecimalFormat[] __asm__("s_095af06c");
extern const char sScriptOpenFileFailedGet[] __asm__("s_095af070");
extern const char sScriptGetBlockFailed[] __asm__("s_095af094");
extern const char sScriptCRCNOK[] __asm__("s_095af0b4");
extern const char sTmpSWDLscriptSh[] __asm__("s_095af0c8");
extern const char sScriptOpenFileFailedWrite[] __asm__("s_095af0e0");
extern const char sScriptWriteBlockFailed[] __asm__("s_095af108");
extern const char sScriptChmodFailed[] __asm__("s_095af128");
extern const char sScriptStart[] __asm__("s_095af140");
extern const char sBackground[] __asm__("s_095af158");
extern const char sScriptFinished[] __asm__("s_095af18c");
extern const char sScriptMaxTimeFor[] __asm__("s_095af1a0");
extern const char sSeparator[] __asm__("s_095af1bc");
extern const char sQueueScript[] __asm__("s_095af1cc");
extern const char sPre[] __asm__("s_095af1c0");
extern const char sPost[] __asm__("s_095af1c4");
extern const char sIgnoreScript[] __asm__("s_095af1f4");
extern const char sTODO[] __asm__("s_095af230");
extern const char sDONE[] __asm__("s_095af238");

class CSwdlCrc32 {
public:
    CSwdlCrc32(int table);
    ~CSwdlCrc32();
    void update(unsigned char value) __asm__("FUN_08c7cdf4");
    unsigned value() const { return m_value; }

private:
    void *m_vtable;
    int m_table;
    unsigned m_value;
};

class CSwdlArrayHolder {
public:
    CSwdlArrayHolder(char *data, int owner);
    ~CSwdlArrayHolder();
    char *data() const __asm__("FUN_0860aaf0");

private:
    char *m_data;
    int m_owner;
};

int isDeviceListed(const CHBString &device, const CHBList<CHBString> &metaInfo) __asm__("FUN_0860d8b0");
int findName(const CHBList<CHBString> &names, const CHBString &name) __asm__("FUN_080af8b8");
unsigned secondsNow(unsigned *seconds) __asm__("FUN_0804ba6c");
void seedRandom(unsigned seed) __asm__("FUN_0804b8e4");
int nextRandom() __asm__("FUN_0804ae9c");
int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
int changeMode(const char *path, int mode) __asm__("FUN_086e95a8");
int hbSystem(const char *command) __asm__("FUN_085d08d4");

void CASWDLScriptManager::removeFiles()
{
    CAWriteFFSDataTarget file;
    file.remove(CSwdlString(sTmpSWDLScriptResult));
    if (!m_file.isEmpty())
        file.remove(CSwdlString(m_file));
}

int CASWDLScriptManager::checkCRC(unsigned crc, const char *data, unsigned size)
{
    CHBTrace trace(&traceScript);
    const CSwdlMetaInfo *metaInfo = CASWDownloadCtrlDataContainer::instance()->metaInfo();
    int skip;
    if ((skip = (metaInfo->isSet(CSwdlString(sSkipCRC)) || metaInfo->isSet(CSwdlString(sSkipScriptCRC))))) {
        trace.info(sScriptCRCIsSkipped);
        return 1;
    }
    CSwdlCrc32 check(1);
    for (unsigned i = 0; i < size; i++)
        check.update(data[i]);
    if (trace.isEnabled(64))
        trace.debug(sScriptCRC0xVs0x, check.value(), crc);
    int valid = 1;
    if (check.value() != crc) {
        hbAssertFailed(355, sSourceFile);
        valid = 0;
    }
    return valid;
}

int CASWDLScriptManager::readScript(CSwdlScript &script, int pre, const CHBString &device)
{
    CHBTrace trace(&traceScript);
    const CSwdlMetaInfo *metaInfo = CASWDownloadCtrlDataContainer::instance()->metaInfo();
    CSwdlString section = CSwdlString(sSectionStart) + CSwdlString(device) + CSwdlString(sSectionEnd);
    CSwdlString path = metaInfo->value(section, CSwdlString(pre ? sScriptPre : sScriptPost));
    CSwdlString name = metaInfo->value(section, CSwdlString(pre ? sScriptPreName : sScriptPostName));
    CSwdlString crc = metaInfo->value(section, CSwdlString(pre ? sScriptPreCRC : sScriptPostCRC));
    CSwdlString maxTime = metaInfo->value(section, CSwdlString(pre ? sScriptPreMaxTime : sScriptPostMaxTime));
    if (path.isEmpty() || name.isEmpty() || crc.isEmpty() || maxTime.isEmpty()) {
        if (trace.isEnabled(64))
            trace.debug(sScriptEmptyStringFor, device.c_str(), pre, path.c_str(), name.c_str(), crc.c_str(),
                        maxTime.c_str());
        return 0;
    }
    if (path.startsWith(CSwdlString(sCurrentDirectory)))
        script.m_path = (CASWDownloadCtrlDataContainer::instance()->mediumPath() + CSwdlString(sSlash) + path)
                            .toHBString();
    else
        script.m_path = path.toHBString();
    script.m_name = name.toHBString();
    scanText(crc.c_str(), sHexFormat, &script.m_crc);
    scanText(maxTime.c_str(), sDecimalFormat, &script.m_maxTime);
    return 1;
}

int CASWDLScriptManager::startScript(const CSwdlScript &script)
{
    CHBTrace trace(&traceScript);
    removeFiles();
    CAGetFFSDataTarget source;
    int failed = source.open(CSwdlString(script.m_path), 1, 1) ^ 1;
    if (failed) {
        trace.error(sScriptOpenFileFailedGet, script.m_path.c_str());
        return 0;
    }
    CSwdlArrayHolder block(new char[0x80000], 1);
    unsigned size = 0;
    if (!source.readBlock(block.data(), 0x80000, &size)) {
        trace.error(sScriptGetBlockFailed, script.m_path.c_str());
        return 0;
    }
    source.close();
    if (!checkCRC(script.m_crc, block.data(), size)) {
        trace.error(sScriptCRCNOK, script.m_path.c_str());
        return 0;
    }
    seedRandom(secondsNow(0));
    m_file.format(sTmpSWDLscriptSh, nextRandom());
    CAWriteFFSDataTarget file;
    int openFailed = file.open(CSwdlString(m_file.c_str()), 1) ^ 1;
    if (openFailed) {
        trace.error(sScriptOpenFileFailedWrite, m_file.c_str(), script.m_path.c_str());
        return 0;
    }
    if (!file.writeBlock(block.data(), size)) {
        trace.error(sScriptWriteBlockFailed, script.m_path.c_str());
        return 0;
    }
    file.close();
    if (changeMode(m_file.c_str(), 0700)) {
        trace.error(sScriptChmodFailed, script.m_path.c_str());
        return 0;
    }
    if (trace.isEnabled(64))
        trace.debug(sScriptStart, script.m_path.c_str(), m_file.c_str());
    hbSystem((m_file + CHBString(sBackground)).c_str());
    m_timer.start(script.m_maxTime * 1000, 1);
    return 1;
}

int CASWDLScriptManager::isRunning()
{
    CHBTrace trace(&traceScript);
    if (m_index == -1)
        return 0;
    if (isFinished()) {
        if (trace.isEnabled(64))
            trace.debug(sScriptFinished, scripts()[m_index].m_path.c_str());
        m_timer.stop();
        m_index++;
        return startNext();
    }
    return 1;
}

void CASWDLScriptManager::onTimer(int timer)
{
    CHBTrace trace(&traceScript);
    if (m_timer.isExpired(timer)) {
        if (trace.isEnabled(64))
            trace.debug(sScriptMaxTimeFor, scripts()[m_index].m_path.c_str(), m_file.c_str());
        m_index++;
        if (!startNext())
            m_index = -1;
    }
}

inline int isSelected(const CHBString &name, const CHBList<CHBString> &metaInfo, int all)
{
    return (all && !isDeviceListed(name, metaInfo)) || (!all && isDeviceListed(name, metaInfo));
}

void CASWDLScriptManager::queueScripts(int all, const CHBList<CHBString> &metaInfo, const CHBString &suffix,
                                       CHBList<CSwdlScript> &scripts, int pre)
{
    CHBTrace trace(&traceScript);
    scripts.clear();
    CHBList<CHBString> queued;
    for (unsigned short i = 0; i < metaInfo.count(); i++) {
        const CHBString &line = metaInfo[i];
        if (line.at(0) == '[') {
            CHBStringIterator end = line.find(suffix);
            if (end != line.end()) {
                CHBString section = line.left(end);
                CHBString name = section.mid(section.length() - 1);
                if (isSelected(name, metaInfo, all)) {
                    CHBStringIterator separator = name.find(CHBString(sSeparator));
                    CHBString device = name.left(separator);
                    CSwdlScript script;
                    if (readScript(script, pre, device)) {
                        if (findName(queued, device) == -1) {
                            if (trace.isEnabled(64))
                                trace.debug(sQueueScript, pre ? sPre : sPost, script.m_path.c_str(),
                                            script.m_name.c_str(), device.c_str());
                            scripts.append(script);
                            queued.append(device);
                        } else {
                            if (trace.isEnabled(64))
                                trace.debug(sIgnoreScript, pre ? sPre : sPost, script.m_path.c_str(),
                                            script.m_name.c_str(), device.c_str());
                        }
                    }
                }
            }
        }
    }
}

void CASWDLScriptManager::setDevices(int all, const CHBList<CHBString> &metaInfo)
{
    m_all = all;
    queueScripts(all, metaInfo, CHBString(sTODO), m_preScripts, 1);
    queueScripts(all, metaInfo, CHBString(sDONE), m_postScripts, 0);
}
