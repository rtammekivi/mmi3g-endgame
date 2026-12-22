/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo requestTrace __asm__("d_09d800d8");
extern const char sourceFile[] __asm__("s_099cfa14");
extern const char startViewRequest[] __asm__("s_099d03b8");
extern const char viewWindowRequest[] __asm__("s_099d03dc");
extern const char startSpellerRequest[] __asm__("s_099d0404");
extern const char spellerAddCharsRequest[] __asm__("s_099d042c");
extern const char spellerRemoveCharRequest[] __asm__("s_099d0458");
extern const char importVCardRequest[] __asm__("s_099d0484");
extern const char abortImportRequest[] __asm__("s_099d04ac");
extern const char exportVCardRequest[] __asm__("s_099d04d4");
extern const char abortExportRequest[] __asm__("s_099d04fc");
extern const char setSortOrderRequest[] __asm__("s_099d0524");

class CSPHVCardExchangeListener;

class CDSIVCardExchangeProxy {
public:
    int requestStartView(CSPHVCardExchangeListener *listener, const int &view, int mode) __asm__("FUN_091c4860");
    int requestViewWindow(CSPHVCardExchangeListener *listener, int first, int count, const int &options) __asm__("FUN_091c48bc");
    int requestStartSpeller(CSPHVCardExchangeListener *listener, const int &speller, int mode) __asm__("FUN_091c4920");
    int requestSpellerAddChars(CSPHVCardExchangeListener *listener, const int &characters) __asm__("FUN_091c4980");
    int requestSpellerRemoveChar(CSPHVCardExchangeListener *listener) __asm__("FUN_091c49e4");
    int requestImportVCard(CSPHVCardExchangeListener *listener, const int &source, const int &target, const int &options) __asm__("FUN_091c4da0");
    void requestAbortImport() __asm__("FUN_091c4a2c");
    int requestExportVCard(CSPHVCardExchangeListener *listener, const int &source, const int &target, const int &format, const int &options, const int &name) __asm__("FUN_091c4d0c");
    void requestAbortExport() __asm__("FUN_091c4a54");
    int requestSetSortOrder(CSPHVCardExchangeListener *listener, const int &order) __asm__("FUN_091c4a7c");
};

struct CSPHVCardExchangeSARequest {
    short m_client;
    short m_type;
    int m_id;
    int m_view;
    int m_viewMode;
    int m_first;
    int m_count;
    int m_options;
    int m_speller;
    int m_spellerMode;
    int m_characters;
    char m_60[4];
    int m_importSource;
    int m_importTarget;
    int m_importOptions;
    char m_76[20];
    int m_exportSource;
    int m_exportTarget;
    int m_exportFormat;
    int m_exportOptions;
    int m_exportName;
    char m_116[20];
    int m_sortOrder;
};

struct CSPHVCardExchangeSAMessage {
    char m_0[20];
    CSPHVCardExchangeSARequest m_request;
};

class CSPHVCardExchangeListener {
    char m_0[32];
};

class CSPHVCardExchangeSA {
public:
    void onMessage(CSPHVCardExchangeSAMessage *const message) __asm__("FUN_0911e480");

private:
    bool isForeign(CSPHVCardExchangeSARequest *request) __asm__("FUN_086fd83c");
    const char *name() __asm__("FUN_086fcfd8");

    char m_0[148];
    CSPHVCardExchangeListener m_listener;
    CDSIVCardExchangeProxy *m_proxy;
};

void CSPHVCardExchangeSA::onMessage(CSPHVCardExchangeSAMessage *const message)
{
    CHBTrace trace(&requestTrace);
    CSPHVCardExchangeSARequest *request = &message->m_request;
    if (isForeign(request))
        return;
    if (request->m_type == 1000) {
        trace.info(startViewRequest, name());
        if (!m_proxy)
            hbAssertFailed(572, sourceFile);
        m_proxy->requestStartView(&m_listener, request->m_view, request->m_viewMode);
    } else if (request->m_type == 1001) {
        trace.info(viewWindowRequest, name());
        if (!m_proxy)
            hbAssertFailed(580, sourceFile);
        m_proxy->requestViewWindow(&m_listener, request->m_first, request->m_count, request->m_options);
    } else if (request->m_type == 1002) {
        trace.info(startSpellerRequest, name());
        if (!m_proxy)
            hbAssertFailed(588, sourceFile);
        m_proxy->requestStartSpeller(&m_listener, request->m_speller, request->m_spellerMode);
    } else if (request->m_type == 1003) {
        trace.info(spellerAddCharsRequest, name());
        if (!m_proxy)
            hbAssertFailed(596, sourceFile);
        m_proxy->requestSpellerAddChars(&m_listener, request->m_characters);
    } else if (request->m_type == 1004) {
        trace.info(spellerRemoveCharRequest, name());
        if (!m_proxy)
            hbAssertFailed(604, sourceFile);
        m_proxy->requestSpellerRemoveChar(&m_listener);
    } else if (request->m_type == 1005) {
        trace.info(importVCardRequest, name());
        if (!m_proxy)
            hbAssertFailed(612, sourceFile);
        m_proxy->requestImportVCard(&m_listener, request->m_importSource, request->m_importTarget, request->m_importOptions);
    } else if (request->m_type == 1006) {
        trace.info(abortImportRequest, name());
        if (!m_proxy)
            hbAssertFailed(620, sourceFile);
        m_proxy->requestAbortImport();
    } else if (request->m_type == 1007) {
        trace.info(exportVCardRequest, name());
        if (!m_proxy)
            hbAssertFailed(628, sourceFile);
        m_proxy->requestExportVCard(&m_listener, request->m_exportSource, request->m_exportTarget, request->m_exportFormat, request->m_exportOptions, request->m_exportName);
    } else if (request->m_type == 1008) {
        trace.info(abortExportRequest, name());
        if (!m_proxy)
            hbAssertFailed(636, sourceFile);
        m_proxy->requestAbortExport();
    } else if (request->m_type == 1009) {
        trace.info(setSortOrderRequest, name());
        if (!m_proxy)
            hbAssertFailed(644, sourceFile);
        m_proxy->requestSetSortOrder(&m_listener, request->m_sortOrder);
    }
}
