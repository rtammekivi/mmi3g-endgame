/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16CPMMEBaseDBLCtrlC2Ev=0x087d304c _ZN18CPlayerDBLSyncBaseC2Ev=0x09189b94 _ZN19CMediastoreListenerC2Ev=0x084666e0 _ZTV18CPMMEPlayerDBLCtrl=0x09605d78 _ZN18CPMMEPlayerDBLCtrlC1Ev=0x087aa3d0 */
#include "CPMMEBaseDBLCtrl.h"
#include "CPMediaListCtrl.h"

extern const char sqlPlayerSelect1[] __asm__("s_09605e9c");
extern const char sqlPlayerSelect2[] __asm__("s_09605eec");
extern const char sqlPlayerSelect3[] __asm__("s_09605fdc");
extern const char sqlPlayerSelect4[] __asm__("s_096060b8");
extern const char sqlPlayerSelect5[] __asm__("s_09606174");
extern const char sqlPlayerSelect6[] __asm__("s_09606274");
extern const char sqlPlayerSelect7[] __asm__("s_09606364");
extern const char sqlPlayerSelect8[] __asm__("s_09606420");
extern const char sqlPlayerSelect9[] __asm__("s_096064e0");
extern const char sqlPlayerSelect10[] __asm__("s_096065a0");
extern const char sqlPlayerSelect11[] __asm__("s_096065ec");
extern const char sqlPlayerSelect12[] __asm__("s_09606718");
extern const char sqlPlayerSelect13[] __asm__("s_09606828");
extern const char sqlPlayerSelect14[] __asm__("s_096068dc");
extern const char sqlPlayerSelect15[] __asm__("s_09606a28");
extern const char sqlPlayerSelect16[] __asm__("s_09606b5c");
extern const char sqlPlayerSelect17[] __asm__("s_09606c10");
extern const char sqlPlayerSelect18[] __asm__("s_09606cc8");

class CPlayerDBLSyncBase {
public:
    CPlayerDBLSyncBase();
    virtual ~CPlayerDBLSyncBase();
    virtual void syncSlot2();
    virtual void syncSlot3();
    virtual void syncSlot4();
    virtual void syncSlot5();
    virtual void syncSlot6();
    virtual void syncSlot7();

private:
    int m_4[26];
};

class CPMMEPlayerDBLCtrl : public CPMMEBaseDBLCtrl, public CPlayerDBLSyncBase, public CMediastoreListener {
public:
    CPMMEPlayerDBLCtrl();
    virtual ~CPMMEPlayerDBLCtrl();
    virtual void playerSlot27();
    virtual void playerSlot28();
    virtual void playerSlot29();

private:
    int m_isUpdateNeeded;
    int m_isUpdateForced;
    int m_isUpdating;
    int m_isQueryPending;
    int m_214[2];
    CMediaResultSet *m_updateQuery;
    int m_extraUpdate;
    int m_forcedExtraUpdate;
    int m_dummyPurge;
    CHBString m_select1;
    CHBString m_select2;
    CHBString m_select3;
    CHBString m_select4;
    CHBString m_select5;
    CHBString m_select6;
    CHBString m_select7;
    CHBString m_select8;
    CHBString m_select9;
    CHBString m_select10;
    CHBString m_select11;
    CHBString m_select12;
    CHBString m_select13;
    CHBString m_select14;
    CHBString m_select15;
    CHBString m_select16;
    CHBString m_select17;
    CHBString m_select18;
    int m_274;
};

CPMMEPlayerDBLCtrl::CPMMEPlayerDBLCtrl()
    : m_isUpdateNeeded(0), m_isUpdateForced(0), m_isUpdating(0), m_isQueryPending(0), m_updateQuery(0),
      m_extraUpdate(0), m_forcedExtraUpdate(0), m_dummyPurge(0),
      m_select1(sqlPlayerSelect1),
      m_select2(sqlPlayerSelect2),
      m_select3(sqlPlayerSelect3),
      m_select4(sqlPlayerSelect4),
      m_select5(sqlPlayerSelect5),
      m_select6(sqlPlayerSelect6),
      m_select7(sqlPlayerSelect7),
      m_select8(sqlPlayerSelect8),
      m_select9(sqlPlayerSelect9),
      m_select10(sqlPlayerSelect10),
      m_select11(sqlPlayerSelect11),
      m_select12(sqlPlayerSelect12),
      m_select13(sqlPlayerSelect13),
      m_select14(sqlPlayerSelect14),
      m_select15(sqlPlayerSelect15),
      m_select16(sqlPlayerSelect16),
      m_select17(sqlPlayerSelect17),
      m_select18(sqlPlayerSelect18),
      m_274(0)
{
    m_mediastore->attach(0x80000001, this);
}
