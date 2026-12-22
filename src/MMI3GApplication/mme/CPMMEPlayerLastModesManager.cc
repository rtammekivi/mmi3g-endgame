/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9SLastModeC1Ev=0x087b2ba4 _ZN9SLastModeC1ERKS_=0x087b3290 _ZN9SLastModeD1Ev=0x087b2b70 */
#include "CMediaQuery.h"

class CPMMEPlayerLastModesManager;

typedef void (CPMMEPlayerLastModesManager::*LastModesQueryHandler)(int id, CMediaResultSet *result);

class CLastModesQueryExecutor {
public:
    CMediaResultSet *select(LastModesQueryHandler handler, int id, int count, const CHBString &sql, int start, int a,
                            int b, int c, int d, int e) __asm__("FUN_087b4d90");

private:
    int m_0[14];
};

struct SLastMode {
    SLastMode();
    SLastMode(const SLastMode &mode);
    SLastMode &operator=(const SLastMode &mode) __asm__("FUN_087b330c");
    void set(const unsigned long long &device, const unsigned long long &medium, const CHBString &serial)
        __asm__("FUN_087b3af0");
    ~SLastMode();
    const unsigned long long &getDeviceID() const { return deviceID; }
    const unsigned long long &getMediumID() const { return mediumID; }

    unsigned long long deviceID;
    unsigned long long mediumID;
    long long time;
    unsigned long long entryID;
    long long tracksessionID;
    int browseMode;
    int entryCount;
    int contentFilter;
    int startup;
    CHBString fileName;
    CHBString serialNumber;
    CFolderPath folderPath;
};

class CLastModeList {
public:
    SLastMode &operator[](int i) __asm__("FUN_087b2c68");
    const SLastMode &operator[](int i) const __asm__("FUN_087b2df4");
    const SLastMode &at(int i) const { return (*this)[i]; }
    void append(const SLastMode &mode) __asm__("FUN_087b3980");
    int size() const { return m_count; }

private:
    int m_count;
    int m_4[28];
};

struct SPersistentLastModes {
    int m_0[6];
    CLastModeList modes;
};

class CLastModesPersistency {
public:
    const SPersistentLastModes &get() const __asm__("FUN_087b2af8");
};

class CPMMEPlayerLastModesManager {
public:
    void setTracksession(unsigned mediumID, const unsigned long long &deviceID, const CHBString &serialNumber,
                         const long long &tracksessionID) __asm__("FUN_087b2ca0");
    void dump() const __asm__("FUN_087b2e2c");
    SLastMode getLastMode(const unsigned long long &deviceID, const unsigned long long &mediumID,
                          const CHBString &serialNumber, const int &disabled) __asm__("FUN_087b3bbc");
    void loadLastModes() __asm__("FUN_087b4f84");
    void queryTracksessions() __asm__("FUN_087b4ecc");

private:
    int m_0[8];
    CLastModeList m_modes;
    int m_tracksessionsLoaded;
    CLastModesPersistency *m_persistency;
    CMediaDMSFacade *m_dmsFacade;
    int m_loaded;
    CLastModesQueryExecutor m_executor;
};

extern const LastModesQueryHandler onTracksessions __asm__("d_0960cda8");
extern const CHBTraceInfo traceSetTracksession __asm__("d_09cf9c48");
extern const CHBTraceInfo traceGetLastMode __asm__("d_09cf9cd8");
extern const char sFoundNoSerial[] __asm__("s_0960c9cc");
extern const char sFoundBySerial[] __asm__("s_0960ca2c");
extern const char sNoLastMode[] __asm__("s_0960ca8c");
extern const CHBTraceInfo traceDump __asm__("d_09cf9cc0");
extern const CHBTraceInfo traceLoadLastModes __asm__("d_09cf9ca8");
extern const CHBTraceInfo traceQueryTracksessions __asm__("d_09cf9c6c");
extern const char sQueryingTracksessions[] __asm__("s_0960cd48");
extern const char sqlTracksessions[] __asm__("s_0960cd80");
extern const char sNotLoaded[] __asm__("s_0960cdb0");
extern const char sSetByMediumID[] __asm__("s_0960c4b8");
extern const char sSetBySerialNumber[] __asm__("s_0960c508");
extern const char sHas[] __asm__("s_0960c560");
extern const char sHasNo[] __asm__("s_0960c564");
extern const char sTrue[] __asm__("s_0960c56c");
extern const char sFalse[] __asm__("s_0960c574");
extern const char sDumping[] __asm__("s_0960c57c");
extern const char sEmpty[] __asm__("s_0960c5ac");
extern const char sFolder[] __asm__("s_0960c5b0");
extern const char sLastMode[] __asm__("s_0960c5bc");
extern const char sDumpEnd[] __asm__("s_0960c660");
extern const char sListEmpty[] __asm__("s_0960c664");
extern const char sPersistentIgnored[] __asm__("s_0960ce40");
extern const char sResumingQuery[] __asm__("s_0960cef0");
extern const char sLoaded[] __asm__("s_0960cf44");

void CPMMEPlayerLastModesManager::setTracksession(unsigned mediumID, const unsigned long long &deviceID,
                                                  const CHBString &serialNumber, const long long &tracksessionID)
{
    CHBTrace trace(&traceSetTracksession);
    if (serialNumber.isEmpty()) {
        for (int i = 0; i < m_modes.size(); i++) {
            if (m_modes[i].getMediumID() == mediumID && m_modes[i].getDeviceID() == deviceID) {
                trace.info(sSetByMediumID, tracksessionID, mediumID, deviceID);
                m_modes[i].tracksessionID = tracksessionID;
            }
        }
    } else {
        for (int i = 0; i < m_modes.size(); i++) {
            if (m_modes[i].serialNumber == serialNumber && m_modes[i].getDeviceID() == deviceID) {
                trace.info(sSetBySerialNumber, tracksessionID, m_modes[i].getMediumID(), deviceID, serialNumber.c_str());
                m_modes[i].tracksessionID = tracksessionID;
            }
        }
    }
}

SLastMode CPMMEPlayerLastModesManager::getLastMode(const unsigned long long &deviceID,
                                                   const unsigned long long &mediumID,
                                                   const CHBString &serialNumber, const int &disabled)
{
    CHBTrace trace(&traceGetLastMode);
    SLastMode result;
    result.set(deviceID, mediumID, serialNumber);
    bool found = false;
    if (disabled == 0) {
        if (serialNumber.isEmpty()) {
            for (int i = 0; i < m_modes.size(); i++) {
                if (m_modes.at(i).deviceID == deviceID && m_modes.at(i).mediumID == mediumID) {
                    trace.info(sFoundNoSerial, mediumID, deviceID, m_modes.at(i).tracksessionID);
                    result = m_modes.at(i);
                    found = true;
                    break;
                }
            }
        } else {
            for (int i = 0; i < m_modes.size(); i++) {
                if (m_modes.at(i).serialNumber == serialNumber && deviceID == m_modes.at(i).deviceID) {
                    trace.info(sFoundBySerial, serialNumber.c_str(), m_modes.at(i).mediumID, deviceID,
                               m_modes.at(i).tracksessionID);
                    result = m_modes.at(i);
                    result.deviceID = deviceID;
                    result.mediumID = mediumID;
                    found = true;
                    break;
                }
            }
        }
    }
    if (!found) {
        trace.info(sNoLastMode, mediumID, deviceID, serialNumber.c_str());
    }
    return result;
}

void CPMMEPlayerLastModesManager::dump() const
{
    CHBTrace trace(&traceDump);
    if (m_modes.size() > 0) {
        if (trace.isEnabled(8)) {
            if (trace.isEnabled(64))
                trace.debug(sDumping, m_modes.size(), m_dmsFacade ? sHas : sHasNo,
                            m_tracksessionsLoaded ? sTrue : sFalse);
            CHBString path;
            CHBString folder;
            for (int i = 0; i < m_modes.size(); i++) {
                path = sEmpty;
                for (int j = 0; j < m_modes.at(i).folderPath.size(); j++) {
                    folder.format(sFolder, m_modes.at(i).folderPath[j].name.c_str(), m_modes.at(i).folderPath[j].getId());
                    path.append(folder);
                }
                if (trace.isEnabled(64))
                    trace.debug(sLastMode, m_modes.at(i).deviceID, m_modes.at(i).mediumID, m_modes.at(i).entryID,
                                m_modes.at(i).fileName.c_str(), m_modes.at(i).time, m_modes.at(i).contentFilter ? sTrue : sFalse,
                                path.c_str(), m_modes.at(i).startup ? sTrue : sFalse, m_modes.at(i).browseMode,
                                m_modes.at(i).tracksessionID, m_modes.at(i).serialNumber.c_str(), m_modes.at(i).entryCount);
            }
            trace.info(sDumpEnd);
        }
    } else {
        trace.info(sListEmpty);
    }
}

void CPMMEPlayerLastModesManager::loadLastModes()
{
    CHBTrace trace(&traceLoadLastModes);
    const CLastModeList &modes = m_persistency->get().modes;
    for (int i = 0; i < modes.size(); i++) {
        int isNew = 1;
        for (int j = 0; j < m_modes.size(); j++) {
            if (modes[i].getDeviceID() == m_modes[j].deviceID)
                isNew = 0;
        }
        if (isNew == 1) {
            SLastMode mode(modes[i]);
            mode.startup = 1;
            m_modes.append(mode);
        } else {
            trace.error(sPersistentIgnored, modes[i].getDeviceID(), modes[i].getMediumID());
        }
    }
    m_loaded = 1;
    dump();
    if (m_dmsFacade) {
        trace.info(sResumingQuery);
        queryTracksessions();
    } else {
        trace.info(sLoaded);
    }
}

void CPMMEPlayerLastModesManager::queryTracksessions()
{
    CHBTrace trace(&traceQueryTracksessions);
    if (m_loaded) {
        trace.info(sQueryingTracksessions);
        CHBString sql(sqlTracksessions);
        m_executor.select(onTracksessions, 1, -1, sql, 0, -1, 0, 0, 0, -1);
    } else {
        trace.warning(sNotLoaded);
    }
}
