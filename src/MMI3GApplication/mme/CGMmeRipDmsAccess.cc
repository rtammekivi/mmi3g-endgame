/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZTV17CGMmeRipDmsAccess=0x09500be4 _ZN17CGMmeRipDmsAccessC1EP19CGMmeRipDmsListener=0x083eeb74 _ZN17CGMmeRipDmsAccessD0Ev=0x083ee9b4 _ZN17CGMmeRipDmsAccessD1Ev=0x083eea98 _ZN16CDmsViewListenerC2Ev=0x08f95724 _ZN16CDmsViewListenerD2Ev=0x08f95740 _ZN14CDmsStringListC1Ei=0x0806c468 _ZN14CDmsStringListD1Ev=0x0804d4b0 _ZN16CRipFolderFilterC1Ev=0x083ecfa0 _ZdlPv=0x0807e414 */
#include "CGMmeRipDmsAccess.h"

CGMmeRipDmsAccess::CGMmeRipDmsAccess(CGMmeRipDmsListener *listener)
    : m_listener(listener), m_copyQueue(0), m_encodeFormats(0), m_folders(0), m_mediaStores(0), m_moveDelete(0),
      m_folderDelete(0), m_copyQueueSize(0), m_tables(3), m_copyId(0)
{
    m_filter.m_mediaId = 0;
    m_filter.m_name = CHBString();
    m_filter.m_folderId = 0;
    m_filter.m_mode = 0;
}

static inline void releaseView(CMediaResultSet *&view)
{
    if (view) {
        view->release();
        view = 0;
    }
}

CGMmeRipDmsAccess::~CGMmeRipDmsAccess()
{
    releaseView(m_copyQueue);
    releaseView(m_encodeFormats);
    releaseView(m_folders);
    releaseView(m_mediaStores);
    releaseView(m_moveDelete);
    releaseView(m_folderDelete);
    releaseView(m_copyQueueSize);
    if (m_facade) {
        m_facade->disconnect(0, 0);
        m_facade = 0;
    }
}
