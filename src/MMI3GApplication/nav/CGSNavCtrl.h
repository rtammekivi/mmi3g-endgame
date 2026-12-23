#ifndef CGSNAVCTRL_H
#define CGSNAVCTRL_H

#pragma interface
#include "CHBString.h"
#include "CHBTrace.h"
#include "CNavCommand.h"
#include "CNavLocation.h"
#include "CNavStringList.h"

class CNavIdList {
public:
    CNavIdList();
    CNavIdList(const CNavIdList &other);
    ~CNavIdList();
    const int &at(int index) const __asm__("FUN_080a0610");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

class CGSNavTrigger {
public:
    void notify() __asm__("FUN_08db704c");
    CNavCommand *command() __asm__("FUN_08db7f78");

protected:
    CNavCommand *m_command;
};

class CGSNavLastDestinationsTrigger : public CGSNavTrigger {
public:
    CNavCommand *command() __asm__("FUN_08db7fb4");
};

struct SGSNavLocationMode {
    int m_mode;
    int m_id;
};

class CGSNavLocationModeAttribute : public CGSNavTrigger {
public:
    void set(int mode, int id) __asm__("FUN_08db8d60");

private:
    SGSNavLocationMode *m_value;
};

class CGSNavFileTypeAttribute : public CGSNavTrigger {
public:
    void set(int type) __asm__("FUN_08db9aa4");

private:
    int *m_value;
};

class CGSNavFileNameAttribute : public CGSNavTrigger {
public:
    void set(CHBString name, CHBString format, CHBString options) __asm__("FUN_08db9364");

private:
    CHBString *m_value;
};

class CGSNavFileQueryAttribute : public CGSNavTrigger {
public:
    void set(CHBString id, CNavStringList formats, CHBString language, CHBString path, CHBString options) __asm__("FUN_08dbd5f0");

private:
    void *m_value;
};

class CGSNavDestinationIdAttribute : public CGSNavTrigger {
public:
    void set(unsigned id) __asm__("FUN_08db8e28");

private:
    unsigned *m_value;
};

class CGSNavPoiAttribute : public CGSNavTrigger {
public:
    void set(short value, int handle, CHBString text) __asm__("FUN_08dba090");

private:
    void *m_value;
};

class CGSNavTextAttribute : public CGSNavTrigger {
public:
    void set(int type, CHBString text) __asm__("FUN_08db9744");

private:
    void *m_value;
};

class CGSNavFileAttribute : public CGSNavTrigger {
public:
    void set(CHBString query, int id) __asm__("FUN_08db9068");

private:
    void *m_value;
};

class CGSNavDestinationAttribute : public CGSNavTrigger {
public:
    void set(unsigned short type, CHBString query, int id, CHBString name, int flags) __asm__("FUN_08db94cc");

private:
    void *m_value;
};

class CGSNavLocationAttribute : public CGSNavTrigger {
public:
    void set(CNavLocation *location) __asm__("FUN_08dba390");

private:
    CNavLocation **m_value;
};

class CGSNavFlagAttribute : public CGSNavTrigger {
public:
    void set(int value) __asm__("FUN_08db9e74");

private:
    int *m_value;
};

class CGSNavMuteAttribute : public CGSNavTrigger {
public:
    void set(int value) __asm__("FUN_08db8e48");

private:
    int *m_value;
};

class CGSNavStrategyAttribute : public CGSNavTrigger {
public:
    void set(int value) __asm__("FUN_08db8fb4");

private:
    int *m_value;
};

class CGSNavPoiStrategyAttribute : public CGSNavTrigger {
public:
    void set(int value, CNavIdList ids) __asm__("FUN_08dbc9f8");

private:
    void *m_value;
};

class CGSNavPoiCriterionList {
public:
    CGSNavPoiCriterionList(const CGSNavPoiCriterionList &other);
    ~CGSNavPoiCriterionList();
    const int &at(int index) const __asm__("FUN_08dbc890");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

struct SGSNavPoiMode {
    int m_0;
    CNavIdList m_ids;
    unsigned m_mode;
    int m_radius;
    int m_limit;
    CGSNavPoiCriterionList m_criteria;
    int m_handle;
    CNavLocation m_location;
};

class CGSNavPoiModeAttribute : public CGSNavTrigger {
public:
    void set(CGSNavPoiCriterionList criteria, CHBString radius, CHBString limit, const CNavLocation &location) __asm__("FUN_08dbd784");

private:
    void *m_value;
};

class CGSNavInfoPathAttribute : public CGSNavTrigger {
public:
    void set(CHBString path) __asm__("FUN_08dba2b8");

private:
    CHBString *m_value;
};

class CGSNavLocationReference {
public:
    CNavLocation *&location() __asm__("FUN_08db9e94");

private:
    CNavLocation **m_location;
};

class CGSNavResultReference {
public:
    const int &result() const __asm__("FUN_08dba8f8");

private:
    int *m_result;
};

class CGSNavState : public CNavCommand {
public:
    void enter() __asm__("FUN_08db8d84");
    void enter(int request) __asm__("FUN_08db90a0");
    void enterGetDestination(int type) __asm__("FUN_08db9778");
    void enterGetFileInfo(int request, CHBString name) __asm__("FUN_08db9ac4");
    void enterGetFileStatus(CNavCommand *command) __asm__("FUN_08db9898");
    void enterApplication(const CNavLocation &location, int application) __asm__("FUN_08db8d28");
    void setRequest(int request) __asm__("FUN_08daee0c");
};

class CGSNavTimer {
public:
    virtual ~CGSNavTimer();
    virtual void setMode(int mode);
    virtual void start();
};

class CGSNavStubBase;
typedef void (CGSNavStubBase::*GSNavCallback)();

class CGSNavStubBase {
public:
    int createToken() __asm__("FUN_0806fb00");
    void selectToken(int token) __asm__("FUN_0806f7f0");

    virtual void stubSlot0();
    virtual void stubSlot1();
    virtual void stubSlot2();
    virtual void stubSlot3();
    virtual void updateBusy(int isBusy);
    virtual void updateDestinationState(const int &state);
    virtual void updateFileState(const int &state);
    virtual void updateCallback(const GSNavCallback &callback);
    virtual void stubSlot8();
    virtual void updateLocation(CNavLocation *location);
    virtual void stubSlot10();
    virtual void stubSlot11();
    virtual void stubSlot12();
    virtual void stubSlot13();
    virtual void createApplicationName(const CHBString &name);
    virtual void stubSlot15();
    virtual void stubSlot16();
    virtual void stubSlot17();
    virtual void stubSlot18();
    virtual void stubSlot19();
    virtual void stubSlot20();
    virtual void stubSlot21();
    virtual void stubSlot22();
    virtual void stubSlot23();
    virtual void stubSlot24();
    virtual void stubSlot25();
    virtual void stubSlot26();
    virtual void stubSlot27();
    virtual void stubSlot28();
    virtual void stubSlot29();
    virtual void stubSlot30();
    virtual void sendSetPoiModeResult(const int &result, const CHBString &text);
    virtual void stubSlot32();
    virtual void stubSlot33();
    virtual void stubSlot34();
    virtual void stubSlot35();
    virtual void stubSlot36();
    virtual void stubSlot37();
    virtual void sendDestinationNavigableResult(const int &result);
    virtual void sendGetFileInfoFromIdResult(const CNavStringList &ids, const CNavStringList &formats, const int &result,
                                             const CHBString &path);
    virtual void sendGetFileResult(const CHBString &name);
    virtual void sendSetDestinationResult(const CHBString &name, const int &result, const int &reason);
    virtual void sendGetDestinationResult(const int &result, const CHBString &name, const CHBString &text);
    virtual void sendGetFileStatusResult(const CHBString &name, const int &status, const CHBString &text, const int &type);
    virtual void sendGetFileInfoResult(const CHBString &name, const int &result);
    virtual void sendGetDestinationAreaResult(const CHBString &area);
    virtual void sendSetPoiAttributeResult(const int &result);
    virtual void sendPoiModeInfoResult(const int &result);

private:
    int m_4[27];

public:
    const int &requestType() const { return m_requestType; }

private:
    int m_requestType;
    int m_116[18];
};

class CGSNavData {
public:
    CGSNavLocationModeAttribute m_locationMode;
    CGSNavTrigger m_clearLocation;
    CGSNavLocationAttribute m_checkLocation;
    CGSNavTrigger m_clearDestination;
    CGSNavFileTypeAttribute m_fileInfoType;
    CGSNavTrigger m_lastDestinationsFileInfo;
    CGSNavFileAttribute m_file;
    CGSNavFileNameAttribute m_lastDestinationsFile;
    CGSNavDestinationAttribute m_setDestination;
    CGSNavDestinationIdAttribute m_destinationId;
    CGSNavFileQueryAttribute m_fileInfo;
    CGSNavTrigger m_poiInfo;
    CGSNavPoiAttribute m_poiAttribute;
    CGSNavTextAttribute m_destinationText;
    CGSNavTextAttribute m_context;
    CGSNavPoiModeAttribute m_poiMode;
    CGSNavTrigger m_startPoiSearch;
    CGSNavFlagAttribute m_isLocationSet;
    CGSNavLastDestinationsTrigger m_preparedFileStatus;
    CGSNavLastDestinationsTrigger m_fileStatus;
    CGSNavMuteAttribute m_mute;
    int m_328[4];
    CGSNavTrigger m_applicationName;
    int m_348;
    CGSNavPoiStrategyAttribute m_poiStrategy;
    CGSNavStrategyAttribute m_strategy;
    int m_368[2];
    CGSNavLocationReference m_location;
    CNavStringList m_fileIds;
    CNavStringList m_fileFormats;
    int m_fileInfoResult;
    CHBString m_fileInfoPath;
    int m_420[2];
    CHBString m_fileName;
    int m_432[3];
    CHBString m_statusName;
    int m_status;
    CHBString m_statusText;
    int m_456[7];
    CHBString m_destinationName;
    int m_destinationResult;
    int m_destinationReason;
    CNavLocation *m_destinationLocation;
    int m_500[2];
    CHBString m_infoName;
    int m_infoResult;
    int m_516[2];
    int m_poiModeInfo;
    int m_528[3];
    CGSNavResultReference m_navigableResult;
    int m_poiAttributeResult;
    CNavLocation *m_poiAttributeLocation;
    int m_552[2];
    CHBString m_destinationOptions;
    int m_564[3];
    CNavLocation *m_defaultLocation;
    int m_580[3];
    CGSNavTrigger m_clearPoiAttribute;
    CGSNavInfoPathAttribute m_infoPath;
    int m_604[5];
};

class CGSNavCtrl : public CGSNavStubBase, public CGSNavData {
public:
    void requestPOI_ModeInfo() __asm__("FUN_08dba03c");
    void requestSP_mute(const int &isUnmuted, const int &channel) __asm__("FUN_08db8f2c");
    void requestSP_setStrategy(const int &strategy) __asm__("FUN_08db8fd4");
    void requestSP_getLastDestinationsFile(const CHBString &name, const CHBString &options, const CHBString &format) __asm__("FUN_08db93b0");
    void requestSP_setDestinationID(const CHBString &id) __asm__("FUN_08db9694");
    void requestSP_getDestination(const int &type, const CHBString &options) __asm__("FUN_08db9790");
    void responseSP_getFileStatusResult(CNavCommand *command) __asm__("FUN_08db98b0");
    void requestSP_getFileStatus(const int &type) __asm__("FUN_08db997c");
    void requestSP_FileInfo(const int &type, const CHBString &name) __asm__("FUN_08db9af0");
    void requestSP_LastDestinationsFileInfo(const CHBString &name) __asm__("FUN_08db9bc0");
    void requestPOI_setContext(const int &type, const CHBString &context) __asm__("FUN_08db9dec");
    void requestPOI_setLocation(const int &type, const CHBString &location) __asm__("FUN_08db9edc");
    void requestSP_setPoiAttribute(const int &handle, const CHBString &text, const unsigned char &value) __asm__("FUN_08dba0c8");
    void responseSP_getFileResult(int token) __asm__("FUN_08dba20c");
    void responseSP_getFileInfoResult() __asm__("FUN_08dba2e4");
    void responseSP_FileInfoResult(int token, const CHBString &type) __asm__("FUN_08dbcacc");
    void responseSP_setDestinationResult() __asm__("FUN_08dba52c");
    void onDestinationClear() __asm__("FUN_08dba60c");
    void responseSP_setPoiAttributeResult(int token) __asm__("FUN_08dba6e4");
    void onPoiAttributeCleared(int token) __asm__("FUN_08dba940");
    void responsePOI_ModeInfoResult() __asm__("FUN_08dbaa14");
    void responseSP_setDestinationInvalid() __asm__("FUN_08dbaac4");
    void responseSP_DestinationNaviableResult() __asm__("FUN_08dbaebc");
    void requestSP_getFile(const CHBString &type, const int &id, const CHBString &spell, const CHBString &language, const CHBString &name, const CHBString &order) __asm__("FUN_08db90b8");
    void requestSP_setDestination(const int &id, const CHBString &name, const unsigned short &type, const CHBString &fileName, const CHBString &language, const int &flags) __asm__("FUN_08db951c");
    void requestSP_enterApplication(const CNavLocation &location, const int &application) __asm__("FUN_08dbb038");
    void requestSP_getApplicationName(const CHBString &name) __asm__("FUN_08dba1ac");
    void reset(const char *lastDestinationsName) __asm__("FUN_08db8c1c");
    void onTimer(int state) __asm__("FUN_08db8c80");
    void onDestinationSet() __asm__("FUN_08dba3b0");
    void onPoiAttributeSet(int token) __asm__("FUN_08dba75c");
    void responseSP_getDestinationResult(const int &criterion) __asm__("FUN_08dbabd0");
    void responseSP_getDestinationAreaResult() __asm__("FUN_08dbacf4");
    void onGetPoiInfo() __asm__("FUN_08dbaf5c");
    void setLocation(const CNavLocation &location, int isForced) __asm__("FUN_08dbc900");
    void requestSP_getFileFromDBID(const CHBString &id, const CNavStringList &formats, const CHBString &language, const CHBString &name, const CHBString &options) __asm__("FUN_08dbd654");
    void requestSP_setOptions(const CHBString &options) __asm__("FUN_08dbdeb8");
    void requestPOI_setMode(const SGSNavPoiMode &mode) __asm__("FUN_08dbd7e4");
    void requestPOI_setStrategy(const int &strategy) __asm__("FUN_08dbca2c");

private:
    CGSNavTimer *m_poiInfoTimer;
    CHBString m_query;
    CHBString m_lastDestinationsName;
    CHBString m_language;
    int m_statusType;
    CNavLocation m_poiLocation;
    int m_676[5];
    CNavCommand *m_statusCommand;
    int m_poiStrategies[12];
    int m_strategies[3];
    CGSNavState m_fileState;
    int m_776[5];
    CGSNavState m_setDestinationState;
    int m_812[5];
    CGSNavState m_checkLocationState;
    int m_848[5];
    CGSNavState m_destinationIdState;
    int m_884[32];
    CGSNavState m_1012;
    int m_1028[5];
    CGSNavState m_poiInfoState;
    int m_1064[5];
    CGSNavState m_clearLocationState;
    int m_1100[5];
    CGSNavState m_getDestinationState;
    int m_1136[16];
    CGSNavState m_lastDestinationsState;
    int m_1216[16];
    CGSNavState m_poiAttributeState;
    int m_1296[16];
    CGSNavState m_checkPoiAttributeState;
    int m_1376[16];
    CGSNavState m_clearPoiAttributeState;
    int m_1456[16];
    CGSNavState m_fileInfoState;
    int m_1536[16];
    CGSNavState m_fileStatusState;
    int m_1616[16];
    CGSNavState m_applicationState;
    int m_1696[30];
    GSNavCallback m_applicationCallback;
};

#endif
