/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN10CAdbActionC2EP22CVCardExchangePresCtrl=0x088a0854 _ZN16CStartViewActionC1EP22CVCardExchangePresCtrl9EViewTypei=0x088a0910 _ZN17CViewWindowActionC1EP22CVCardExchangePresCtrlxi=0x088a0944 _ZN19CStartSpellerActionC1EP22CVCardExchangePresCtrl9EViewTypei=0x088a097c _ZN24CSpellerRemoveCharActionC1EP22CVCardExchangePresCtrl=0x088a09e8 _ZN18CImportVCardActionC1EP22CVCardExchangePresCtrlRKiS3_RK7CHBListIxE=0x088a1eb8 _ZN18CExportVCardActionC1EP22CVCardExchangePresCtrlRKiRK9CHBStringS3_S3_RK7CHBListIxE=0x088a1da0 _ZTV18CImportVCardAction=0x09691574 _ZTV18CExportVCardAction=0x096915ac _ZN7CHBListIxEC1ERKS0_=0x087d1a14 _ZdaPv=0x0807e79c */

#include "CVCardExchangePresCtrl.h"

extern const CHBTraceInfo traceRequestStartView __asm__("d_09d00240");
extern const char startViewText[] __asm__("s_09690634");
extern const CHBTraceInfo traceRequestViewWindow __asm__("d_09d00198");
extern const char viewWindowText[] __asm__("s_096906b0");
extern const CHBTraceInfo traceRequestStartSpeller __asm__("d_09d001ec");
extern const char startSpellerText[] __asm__("s_096906e0");
extern const CHBTraceInfo traceRequestSpellerRemoveChar __asm__("d_09d001d4");
extern const char spellerRemoveCharText[] __asm__("s_09690750");
extern const CHBTraceInfo traceRequestExportVCard __asm__("d_09d001bc");
extern const char exportVCardText[] __asm__("s_096909e0");
extern const CHBTraceInfo traceRequestImportVCard __asm__("d_09d001c8");
extern const char importVCardText[] __asm__("s_09690a20");

template <> CHBList<long long>::CHBList(const CHBList<long long> &other);

const char *movementName(const int &movement) __asm__("FUN_0887b47c");

class CStartViewAction : public CAdbAction {
public:
    CStartViewAction(CVCardExchangePresCtrl *presCtrl, EViewType viewType, int windowSize);

private:
    int m_12[2];
};

class CViewWindowAction : public CAdbAction {
public:
    CViewWindowAction(CVCardExchangePresCtrl *presCtrl, long long id, int movement);

private:
    int m_12[3];
};

class CStartSpellerAction : public CAdbAction {
public:
    CStartSpellerAction(CVCardExchangePresCtrl *presCtrl, EViewType viewType, int listSize);

private:
    int m_12[2];
};

class CSpellerRemoveCharAction : public CAdbAction {
public:
    CSpellerRemoveCharAction(CVCardExchangePresCtrl *presCtrl);
};

class CImportVCardAction : public CAdbAction {
public:
    CImportVCardAction(CVCardExchangePresCtrl *presCtrl, const int &source, const int &listMode,
                       const CHBList<long long> &ids);
    virtual ~CImportVCardAction();
    virtual void perform();
    virtual const char *name() const;
    virtual int timeout() const;

private:
    int m_source;
    int m_listMode;
    CHBList<long long> m_ids;
};

class CExportVCardAction : public CAdbAction {
public:
    CExportVCardAction(CVCardExchangePresCtrl *presCtrl, const int &destination, const CHBString &path,
                       const int &format, const int &listMode, const CHBList<long long> &ids);
    virtual ~CExportVCardAction();
    virtual void perform();
    virtual const char *name() const;
    virtual int timeout() const;

private:
    int m_destination;
    CHBString m_path;
    int m_format;
    int m_listMode;
    CHBList<long long> m_ids;
};

CExportVCardAction::CExportVCardAction(CVCardExchangePresCtrl *presCtrl, const int &destination,
                                       const CHBString &path, const int &format, const int &listMode,
                                       const CHBList<long long> &ids)
    : CAdbAction(presCtrl), m_destination(destination), m_path(path), m_format(format), m_listMode(listMode),
      m_ids(ids)
{
}

CImportVCardAction::CImportVCardAction(CVCardExchangePresCtrl *presCtrl, const int &source, const int &listMode,
                                       const CHBList<long long> &ids)
    : CAdbAction(presCtrl), m_source(source), m_listMode(listMode), m_ids(ids)
{
}

void CVCardExchangePresCtrl::requestStartView(const EViewType &viewType, const int &windowSize)
{
    CHBTrace trace(&traceRequestStartView);
    trace.info(startViewText, viewType, windowSize);
    m_actions.post(new CStartViewAction(this, viewType, windowSize));
}

void CVCardExchangePresCtrl::requestViewWindow(const long long &id, const int &movement)
{
    CHBTrace trace(&traceRequestViewWindow);
    if (trace.isEnabled(64))
        trace.debug(viewWindowText, id, movementName(movement));
    m_actions.post(new CViewWindowAction(this, id, movement));
}

void CVCardExchangePresCtrl::requestStartSpeller(const EViewType &viewType, const int &listSize)
{
    CHBTrace trace(&traceRequestStartSpeller);
    trace.info(startSpellerText, viewType, listSize);
    m_actions.post(new CStartSpellerAction(this, viewType, listSize));
}

void CVCardExchangePresCtrl::requestSpellerRemoveChar()
{
    CHBTrace trace(&traceRequestSpellerRemoveChar);
    if (trace.isEnabled(64))
        trace.debug(spellerRemoveCharText);
    m_actions.post(new CSpellerRemoveCharAction(this));
}

void CVCardExchangePresCtrl::requestExportVCard(const int &destination, const CHBString &path, const int &format,
                                                const int &listMode, const CHBList<long long> &ids)
{
    CHBTrace trace(&traceRequestExportVCard);
    trace.info(exportVCardText, destination, format, listMode);
    m_actions.post(new CExportVCardAction(this, destination, path, format, listMode, ids));
}

void CVCardExchangePresCtrl::requestImportVCard(const int &source, const int &listMode,
                                                const CHBList<long long> &ids)
{
    CHBTrace trace(&traceRequestImportVCard);
    if (trace.isEnabled(64))
        trace.debug(importVCardText, source, listMode, ids.count());
    m_actions.post(new CImportVCardAction(this, source, listMode, ids));
}
