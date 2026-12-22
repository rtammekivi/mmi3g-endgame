/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN23CAddressbookListEntriesC1Ev=0x0887ae9c _ZN23CAddressbookListEntriesD1Ev=0x0887d570 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#pragma interface

#include "CHBTrace.h"
#include "CHBDmsSqlClient.h"

extern const CHBTraceInfo traceCAddressbookPresCtrlViewGetEntriesOfListChanged __asm__("d_09cff39c");
extern const char s_09681690[];
extern const char s_096816c8[];

class CAddressbookListEntry;

class CAddressbookListEntries {
public:
    CAddressbookListEntries();
    ~CAddressbookListEntries();
    const CAddressbookListEntry &operator[](int index) const __asm__("FUN_0887e99c");

private:
    int m_0[12];
};

class CAddressbookListAnswer {
public:
    void append(const CAddressbookListEntry &entry) __asm__("FUN_0887fe10");
};

int readListEntries(CHBDmsSqlView *view, CAddressbookListEntries &entries) __asm__("FUN_0887fe2c");

class CHBIdList {
public:
    void resize(int count, const long long &item) __asm__("FUN_087d1cac");

private:
    int m_0[7];
};

class CAddressbookQueryMap {
public:
    int find(const int &type) const __asm__("FUN_08880860");
    const CHBString &valueAt(int index) const __asm__("FUN_0887ebf4");

private:
    int m_0[7];
};

class CAddressbookPresCtrlStubs {
public:
    virtual ~CAddressbookPresCtrlStubs();

private:
    int m_4[89];
};

class CAddressbookPresCtrl : public CAddressbookPresCtrlStubs, public CHBDmsSqlClientListener {
public:
    virtual void valuesChanged(CHBDmsSqlView *view) __asm__("FUN_088804f8");

private:
    void viewGetEntriesOfListChanged() __asm__("FUN_08880404");
    void requestIds(const int &type) __asm__("FUN_088808b8");
    void personViewChanged() __asm__("FUN_0887f7d8");
    void idsViewChanged() __asm__("FUN_0887f5a0");
    void countViewChanged() __asm__("FUN_0887ca28");
    void respondIds(const CHBIdList &ids) __asm__("FUN_0887afec");
    void requestNextListEntry() __asm__("FUN_0887ea98");

    int m_364[13];
    CHBDmsSqlClient *m_dms;
    CHBDmsSqlView *m_personView;
    int m_424[6];
    CHBDmsSqlView *m_idsView;
    CAddressbookQueryMap m_idQueries;
    CHBIdList m_ids;
    int m_508[8];
    CHBDmsSqlView *m_listEntryView;
    CHBDmsSqlView *m_countView;
    int m_548[182];
    CAddressbookListAnswer m_listAnswer;
};

void CAddressbookPresCtrl::viewGetEntriesOfListChanged()
{
    CHBTrace trace(&traceCAddressbookPresCtrlViewGetEntriesOfListChanged);
    CAddressbookListEntries entries;
    if (m_listEntryView->state() == 2 && m_listEntryView->status() == 1) {
        if (readListEntries(m_listEntryView, entries) == 1) {
            const CAddressbookListEntry &entry = entries[0];
            m_listAnswer.append(entry);
        } else {
            trace.info(s_09681690);
        }
    } else {
        trace.info(s_096816c8);
    }
    m_listEntryView->release();
    m_listEntryView = 0;
    requestNextListEntry();
}

void CAddressbookPresCtrl::valuesChanged(CHBDmsSqlView *view)
{
    if (view == m_personView)
        personViewChanged();
    else if (view == m_listEntryView)
        viewGetEntriesOfListChanged();
    else if (view == m_idsView)
        idsViewChanged();
    else if (view == m_countView)
        countViewChanged();
}

void CAddressbookPresCtrl::requestIds(const int &type)
{
    m_ids.resize(0, 0);
    int key = type;
    int index = m_idQueries.find(key);
    if (index == -1)
        respondIds(m_ids);
    else
        m_idsView = m_dms->createView(this, m_idQueries.valueAt(index), 0, -1, 0, 0, 0, -1);
}
