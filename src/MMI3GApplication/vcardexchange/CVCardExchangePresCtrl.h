#ifndef CVCARDEXCHANGEPRESCTRL_H
#define CVCARDEXCHANGEPRESCTRL_H

#include "../addressbook/CADBSpeller.h"
#include "../addressbook/CADBView.h"
#include "../addressbook/CAddressbookEntry.h"
#include "CHBList.h"
#include "CHBTrace.h"
#include "CSGMediaDetectorClientBase.h"
#include "CSPHProfileManagerClientBase.h"
#include "CSPProfMgrAdbClientBase.h"
#include "CSPVCardClientBase.h"
#include "CVCardCommand.h"

#pragma interface

class CInterfaceVersion;
class CVCardExchangePresCtrl;

enum EVCardListMode {
    LIST_MODE_ALL,
    LIST_MODE_SELECTED,
    LIST_MODE_UNSELECTED
};

enum EVCardStatus {
    STATUS_ADB_FULL,
    STATUS_MEDIA_REMOVED = 3,
    STATUS_NOT_POSSIBLE,
    STATUS_WRONG_FORMAT,
    STATUS_DUPLICATE
};

inline int hasStatus(unsigned status, EVCardStatus bit)
{
    return (status >> bit) & 1;
}

class CMcdRule {
public:
    int m_0;
    CHBString m_name;
    CHBString m_deviceName;
    CHBString m_mountPath;
    int m_state;
};

class CMcdRuleList {
public:
    int count() const { return m_count; }
    const CMcdRule &operator[](int index) const __asm__("FUN_088214ec");

private:
    int m_count;
};

const char *mcdStateName(const int &state) __asm__("FUN_088a1764");

class CHBThreadAccess {
public:
    CHBThreadAccess();
    virtual ~CHBThreadAccess();

private:
    int m_4[4];
};

class CSPHVCardExchangeStub {
public:
    CSPHVCardExchangeStub();
    virtual ~CSPHVCardExchangeStub();
    virtual void dispatch(CHBMessage *message);
    virtual CInterfaceVersion getInterfaceVersion();
    virtual void setSdCardLeftState(const int &state) __asm__("FUN_091c4130");
    virtual void setSdCardRightState(const int &state) __asm__("FUN_091c40f0");
    virtual void setUSBState(const int &state) __asm__("FUN_091c40b0");
    virtual void attribute7();
    virtual void attribute8();
    virtual void attribute9();
    virtual void attribute10();
    virtual void attribute11();
    virtual void request12();
    virtual void request13();
    virtual void request14();
    virtual void request15();
    virtual void request16();
    virtual void request17();
    virtual void request18();
    virtual void request19();
    virtual void request20();
    virtual void request21();
    virtual void responseViewWindow(const int &error, const CAddressbookListEntries &entries)
        __asm__("FUN_091c4258");
    virtual void responseViewSize();
    virtual void responseSpeller(const int &error, const CAddressbookListEntries &entries, const int &totalHits,
                                 const CHBString &validCharacters, const CHBString &uniqueCharacters,
                                 const int &fullMatch) __asm__("FUN_091c4170");
    virtual void responseImportVCard(const int &error, const int &imported, const int &failed, const int &reason)
        __asm__("FUN_091c3bf4");
    virtual void responseExportVCard(const int &error, const int &exported, const int &failed, const int &reason)
        __asm__("FUN_091c3b38");
    virtual void response27();
    virtual void onConnect();
    virtual void onDisconnect();
    const int &sdCardLeftState() const { return m_sdCardLeftState; }
    const int &sdCardRightState() const { return m_sdCardRightState; }
    const int &usbState() const { return m_usbState; }

private:
    int m_4[26];
    int m_sdCardLeftState;
    int m_sdCardRightState;
    int m_usbState;
    int m_120[13];
};

class CSPVCardExchangeStub {
public:
    CSPVCardExchangeStub();
    virtual ~CSPVCardExchangeStub();
    virtual void dispatch(CHBMessage *message);
    virtual CInterfaceVersion getInterfaceVersion();
    virtual void stub4();
    virtual void onConnect();
    virtual void onDisconnect();

private:
    int m_4[26];
};

class CHBJobListener {
public:
    CHBJobListener();
    void connect() __asm__("FUN_088a0a84");
    void disconnect() __asm__("FUN_088a0aa0");
    virtual ~CHBJobListener();
    virtual void jobFinished();

private:
    int m_4[3];
};

class CVCardMountPaths {
public:
    CVCardMountPaths(int capacity);
    ~CVCardMountPaths();
    int find(const int &storage) const __asm__("FUN_088a3be0");
    const CHBString *const &valueAt(int index) const __asm__("FUN_088a24dc");
    void insert(const int &storage, const CHBString *const &path) __asm__("FUN_088a4c14");

private:
    int m_0[7];
};

class CVCardFileCounts {
public:
    CVCardFileCounts(int capacity);
    ~CVCardFileCounts();
    const unsigned &valueAt(int index) const __asm__("FUN_088a257c");
    void insert(const int &storage, const unsigned &count) __asm__("FUN_088a555c");
    void replace(const int &storage, const unsigned &count) __asm__("FUN_088a4ea8");

private:
    int m_0[7];
};

class CVCardFileNames {
public:
    CVCardFileNames(int capacity);
    ~CVCardFileNames();
    int count() const { return m_count; }
    void append(const CHBString &name) __asm__("FUN_08064d54");

private:
    int m_count;
    int m_4[3];
};

class CAdbAction {
public:
    CAdbAction(CVCardExchangePresCtrl *presCtrl);
    virtual ~CAdbAction();
    virtual void perform();
    virtual const char *name() const;
    virtual int timeout() const;

protected:
    int m_4;
    CVCardExchangePresCtrl *m_presCtrl;
};

class CAdbActionQueue {
public:
    CAdbActionQueue();
    virtual ~CAdbActionQueue();
    void post(CAdbAction *action) __asm__("FUN_08883278");
    void finished() __asm__("FUN_08883070");

private:
    int m_4[9];
};

class CHBJob {
public:
    CHBJob();
    virtual ~CHBJob();
};

class CHBJobId {
public:
    CHBJobId() : m_0(noJob.m_0), m_4(noJob.m_4) {}
    CHBJobId(const CHBJobId &other) : m_0(other.m_0), m_4(other.m_4) {}
    CHBJobId &operator=(const CHBJobId &other)
    {
        m_0 = other.m_0;
        m_4 = other.m_4;
        return *this;
    }

private:
    static const CHBJobId noJob __asm__("d_09d0ad54");

    int m_0;
    int m_4;
};

class CHBWorkerThread {
public:
    CHBWorkerThread(const char *name, int count);
    ~CHBWorkerThread();
    CHBJobId add(CHBJob *job) __asm__("FUN_08305dac");
    void stop() __asm__("FUN_08c779f8");

private:
    int m_0[10];
};

class CVCardParser {
public:
    CVCardParser(CHBList<CAddressbookEntry *> *entries, const CHBList<unsigned long long> *hashcodes);
    virtual ~CVCardParser();
    void setMaxEntries(int maxEntries) __asm__("FUN_088a06f0");
    void reset() __asm__("FUN_088a6670");
    bool parse(const char *data, unsigned size) __asm__("FUN_088a669c");
    int status() const __asm__("FUN_088a0714");
    int isIncomplete() const __asm__("FUN_088a0700");

private:
    int m_4[70];
};

class CVCardExchangePresCtrl : public CHBThreadAccess,
                               public CSPHVCardExchangeStub,
                               public CSPVCardExchangeStub,
                               public CADBViewListener,
                               public CADBSpellerListener,
                               public CSPVCardClientBase,
                               public CSPProfMgrAdbClientBase,
                               public CSPHProfileManagerClientBase,
                               public CSGMediaDetectorClientBase,
                               public CHBDmsSqlClientListener,
                               public CHBJobListener {
public:
    CVCardExchangePresCtrl();
    virtual ~CVCardExchangePresCtrl();
    virtual CInterfaceVersion getInterfaceVersion();
    virtual void requestStartView(const EViewType &viewType, const int &windowSize) __asm__("FUN_088a0c38");
    virtual void requestViewWindow(const long long &id, const int &movement) __asm__("FUN_088a0d68");
    virtual void requestStartSpeller(const EViewType &viewType, const int &listSize) __asm__("FUN_088a0f38");
    virtual void requestSpellerAddChars(const CHBString &characters) __asm__("FUN_088a0fd0");
    virtual void requestSpellerRemoveChar() __asm__("FUN_088a108c");
    virtual void requestImportVCard(const int &source, const int &listMode, const CHBList<long long> &ids)
        __asm__("FUN_088a1f0c");
    virtual void requestAbortImport() __asm__("FUN_088a1478");
    virtual void requestExportVCard(const int &destination, const CHBString &path, const int &format,
                                    const int &listMode, const CHBList<long long> &ids) __asm__("FUN_088a1e08");
    virtual void requestAbortExport() __asm__("FUN_088a15d8");
    virtual void requestViewSize() __asm__("FUN_088a0e44");
    virtual void onIncomingVCard(const int &deviceId) __asm__("FUN_088a165c");
    virtual void onIncomingVCardValidity() __asm__("FUN_088a16c8");
    virtual void viewWindow(int &cta, const int &error, const CAddressbookListEntries &entries)
        __asm__("FUN_088a0d44");
    virtual void v1() __asm__("FUN_088a0eec");
    virtual void viewSize(int &cta, const int &error, const int &size) __asm__("FUN_088a0f14");
    virtual void spellerResult(int &cta, const int &error, const CAddressbookListEntries &entries,
                               const int &totalHits, const CHBString &validCharacters, const CHBString &prefix,
                               const int &reserved) __asm__("FUN_088a23d8");
    virtual void onUnused19() __asm__("FUN_088a0734");
    virtual void onUnused20() __asm__("FUN_088a0754");
    virtual void onUnused21() __asm__("FUN_088a0774");
    virtual void onUnused22() __asm__("FUN_088a0794");
    virtual void onUnused23() __asm__("FUN_088a07b4");
    virtual void onLanguageUpdate() __asm__("FUN_088a0b0c");
    virtual void onMcdRuleListUpdate(const CMcdRuleList &rules, const int &validity) __asm__("FUN_088a4fe4");
    virtual void updateMcdRuleList(const CMcdRuleList &rules) __asm__("FUN_088a07d4");
    virtual void l2() __asm__("FUN_088a0804");
    virtual void stateChanged() __asm__("FUN_088a0824");
    virtual void valuesChanged(CHBDmsSqlView *view) __asm__("FUN_088a4524");
    virtual void transactionResult(const CHBDmsResult &result, const CHBVariant &insertId) __asm__("FUN_088a0844");
    virtual void jobFinished() __asm__("FUN_088a43b0");
    virtual int language() __asm__("FUN_088a17f8");

    int &storageState(int storage) __asm__("FUN_088a0b74");
    void refresh(int storage) __asm__("FUN_088a0bb4");
    void importVCard(const int &source, const int &listMode, const CHBList<long long> &ids) __asm__("FUN_088a4574");
    void exportVCard(const int &destination, const CHBString &path, const int &format, const int &listMode,
                     const CHBList<long long> &ids) __asm__("FUN_088a4060");
    void responseImportVCardResult(const int &error, const int &imported, const int &failed, const int &reason)
        __asm__("FUN_088a13ac");
    void responseExportVCardResult(const int &error, const int &exported, const int &failed, const int &reason)
        __asm__("FUN_088a150c");
    void exportNextEntry() __asm__("FUN_088a2630");
    int openExportFile(const CHBString &name, const CHBString &suffix) __asm__("FUN_088a3c24");

private:
    friend class CVCardCommandHandler;

    void viewResult(const int &error, const CAddressbookListEntries &entries) __asm__("FUN_088a0cc4");
    void spellerResult(const int &error, const CAddressbookListEntries &entries, const int &totalHits,
                       const CHBString &validCharacters, const CHBString &uniqueCharacters, const int &fullMatch)
        __asm__("FUN_088a229c");
    int maxLocalEntries() __asm__("FUN_088a1174");
    int activeProfileStorage() __asm__("FUN_088a11dc");
    int activeLocStorage() __asm__("FUN_088a1250");
    CHBString activeProfileName() __asm__("FUN_088a3814");
    CHBString fileNameOf(const CAddressbookEntry &entry) __asm__("FUN_088a192c");
    CHBString fileSuffixOf(const CAddressbookEntry &entry) __asm__("FUN_088a1a40");
    CHBString statusText(int status) __asm__("FUN_088a1308");
    void replaceIllegalCharacters(char *name, char replacement) __asm__("FUN_088a12b4");
    bool isVCardFile(const char *name) __asm__("FUN_088a17b0");
    bool importFile(const CHBString &path) __asm__("FUN_088a1b70");
    void listVCardFiles(const char *folder, const char *subFolder, CVCardFileNames &names) __asm__("FUN_088a2948");
    void updateFileNames(int storage, const CHBString &path) __asm__("FUN_088a4f0c");
    void importNextFile() __asm__("FUN_088a428c");
    void importFileNameReceived() __asm__("FUN_088a43c4");
    void hashcodesReceived() __asm__("FUN_088a44e0");
    bool readFileName(CHBDmsSqlView *view, CHBString &fileName) __asm__("FUN_088a1810");
    bool readIds(CHBDmsSqlView *view, CHBList<long long> &ids) __asm__("FUN_088a27c8");
    bool readHashcodes(CHBDmsSqlView *view, CHBList<unsigned long long> &hashcodes) __asm__("FUN_088a3964");
    void invertSelection(unsigned count, CHBList<long long> &ids) __asm__("FUN_088a28cc");
    void startExport() __asm__("FUN_088a3e7c");

    CHBDmsSqlClient *m_dms;
    CADBView *m_view;
    CADBSpeller *m_speller;
    CStringList m_fileNames;
    CVCardQueries m_queries;
    CVCardMountPaths m_mountPaths;
    CVCardFileCounts m_fileCounts;
    int m_importTotal;
    unsigned m_exportTotal;
    int m_exportCount;
    unsigned m_importStatus;
    unsigned m_exportStatus;
    CHBList<long long> m_importIds;
    CHBList<long long> m_exportIds;
    int m_format;
    int m_source;
    int m_destination;
    CHBList<unsigned long long> m_hashcodes;
    CHBString m_usbPath;
    CHBString m_sdCardLeftPath;
    CHBString m_sdCardRightPath;
    CHBString m_deviceNames[3];
    CHBString m_devicePaths[3];
    CHBDmsSqlView *m_fileNameView;
    CHBDmsSqlView *m_hashcodeView;
    CHBDmsSqlView *m_candidateView;
    int m_file;
    CHBString m_fileName;
    CHBList<CAddressbookEntry *> m_entries;
    CAddressbookEntry m_entry;
    CVCardCommandHandler *m_commandHandler;
    CHBWorkerThread m_thread;
    CHBJobId m_importJob;
    int m_usbState;
    int m_sdCardLeftState;
    int m_sdCardRightState;
    EViewType m_viewType;
    EViewType m_spellerType;
    int m_windowSize;
    int m_listSize;
    CVCardParser m_parser;
    CAdbActionQueue m_actions;
};

void joinPath(const CHBString &folder, const CHBString &name, CHBString &path) __asm__("FUN_088a1130");

#endif
