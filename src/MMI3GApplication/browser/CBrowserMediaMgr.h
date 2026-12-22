#ifndef CBROWSERMEDIAMGR_H
#define CBROWSERMEDIAMGR_H
#pragma interface

#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

struct CFile;
extern "C" CFile *fopen(const char *, const char *);
extern "C" int fclose(CFile *);

enum EMediumState { MEDIUM_READY = 2, MEDIUM_INVALID = 3 };

struct SBrowserMediaInfo {
    int m_id;
    int m_type;
    CHBString m_name;
    int m_state;
    int m_10;
};

class CBrowserMediaInfoList {
public:
    void clear() __asm__("FUN_088227ec");
    void append(const SBrowserMediaInfo &info) __asm__("FUN_08822998");
    int count() const { return m_count; }

private:
    int m_count;
};

struct SBrowserLanguage {
    SBrowserLanguage();

    int m_0;
    CHBString m_label;
    CHBString m_url;
    CHBString m_version;
};

class CBrowserLanguageMap {
public:
    SBrowserLanguage *&at(int index) __asm__("FUN_0881fca4");
    void set(const CHBString &name, SBrowserLanguage *const &language) __asm__("FUN_088202ec");
    int find(const CHBString &language) const __asm__("FUN_0881ff90");

private:
    int m_0[6];
};

class CBrowserMedium {
public:
    SBrowserMediaInfo info() const __asm__("FUN_0881f760");
    bool hasLanguage(const CHBString &language) const __asm__("FUN_08820074");
    CBrowserMedium(int id, int type);
    ~CBrowserMedium();
    int id() const __asm__("FUN_0881f7b8");
    int type() const __asm__("FUN_0881f7c8");
    CHBString name() const __asm__("FUN_0881f7d8");
    int isUpdated() const __asm__("FUN_0881f820");
    int state() const __asm__("FUN_0881f830");
    CHBString insertRule() const __asm__("FUN_0881f840");
    CHBString mountPath() const __asm__("FUN_0881f864");
    CHBString mountPathFilter() const __asm__("FUN_0881f888");
    CHBString protocol() const __asm__("FUN_0881f8ac");
    void setName(CHBString name) __asm__("FUN_0881f8d0");
    void setUpdated(int updated) __asm__("FUN_0881f8e8");
    void setState(int state) __asm__("FUN_0881f8f8");
    void setInsertRule(CHBString rule) __asm__("FUN_0881f908");
    void setMountPath(CHBString path) __asm__("FUN_0881f920");
    void setMountPathFilter(CHBString filter) __asm__("FUN_0881f938");
    void setDevicePath(CHBString path) __asm__("FUN_0881f950");
    bool readMetaFile(CFile *file) __asm__("FUN_08820350");

private:
    int m_0;
    int m_id;
    int m_8[9];
    CHBString m_defaultLanguage;
    int m_metaFileValid;
    CBrowserLanguageMap m_languages;
    int m_4c;
};

class CBrowserMediumList {
public:
    CBrowserMediumList(int capacity);
    ~CBrowserMediumList();
    int count() const { return m_count; }
    CBrowserMedium &operator[](int index) const __asm__("FUN_08821524");
    void append(const CBrowserMedium &medium) __asm__("FUN_08822e34");

private:
    int m_count;
    int m_4[8];
};

struct CMcdRule {
    CMcdRule(const CMcdRule &rule);
    ~CMcdRule();

    CHBString m_slot;
    CHBString m_rule;
    CHBString m_devicePath;
    CHBString m_mountPath;
    int m_status;
};

class CMcdRuleList {
public:
    int count() const { return m_count; }
    const CMcdRule &operator[](int index) const __asm__("FUN_088214ec");

private:
    int m_count;
};

class CBrowserMediaMgr;

class CBrowserMediaListener {
public:
    virtual void mediaChanged(CBrowserMediaMgr *manager);
};

class CMediaDetector {
public:
    CMediaDetector(const char *name);
    virtual ~CMediaDetector();

private:
    int m_4[3];
};

class CMcdRuleClient {
public:
    virtual void onMcdRules();

private:
    int m_4[2];
};

class CBrowserMediaMgr : public CMediaDetector, public CMcdRuleClient {
public:
    CBrowserMediaMgr(CBrowserMediaListener *listener);
    virtual ~CBrowserMediaMgr();
    virtual void v2();
    virtual void onMcdRuleListUpdate(const CMcdRuleList &rules, const int &state) __asm__("FUN_08821ef4");
    virtual void v4();
    virtual void informationMedia(const CHBString &rule, const CHBString &mountPath, const CHBString &devicePath)
        __asm__("FUN_0882222c");
    virtual void v6();
    virtual void v7();
    virtual void v8();

    bool isMediumValid(CBrowserMedium &medium, CHBString mountPath) __asm__("FUN_088210f0");
    void dumpMediaList(const CBrowserMediumList &media) __asm__("FUN_0882155c");
    CHBString mountPathByMediumType(int type) __asm__("FUN_088216e0");
    int mediumIdByMountPath(CHBString mountPath) __asm__("FUN_088217d4");
    int mediumIdByMediumType(int type) __asm__("FUN_088218f0");
    int mediumIndex(int id) __asm__("FUN_088219c0");
    void updateMediumState(int id, CHBString mountPath, CHBString devicePath, int state, int updated)
        __asm__("FUN_08821a58");
    CBrowserMedium &medium(int id) __asm__("FUN_08821ba8");
    bool setMediumState(const CHBString &rule, const CHBString &mountPath, const CHBString &devicePath)
        __asm__("FUN_08821c34");
    bool checkIfBoardbookAvailableOnHDD() __asm__("FUN_08822000");
    void fillAvailableMediaList(CBrowserMediaInfoList &list) __asm__("FUN_088229b4");
    bool setCurrentMedium(int id) __asm__("FUN_08822510");
    int addMedium(CHBString name, int type, CHBString insertRule, CHBString mountPathFilter)
        __asm__("FUN_08822e50");

private:
    CBrowserMediumList m_media;
    int m_40[14];
    int m_currentId;
    int m_hddId;
    CBrowserMediaListener *m_listener;
};

#endif
