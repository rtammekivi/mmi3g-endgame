/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN20CVideoConnectionListC1Ev=0x08429bd8 _ZN20CVideoConnectionListD1Ev=0x0805f374 */
#include "CVideoManager.h"

extern const char msgLoadFeature[] __asm__("s_09511ae8");
extern const char msgLoadCheckConnection[] __asm__("s_09511b18");
extern const char msgLoadUnhandled[] __asm__("s_09511b68");
extern const char msgLoadFinished[] __asm__("s_09511bac");

void CVideoManager::loadPersistencyFeature(const int &feature)
{
    CHBTrace trace(&traceVideoManagerRequest);
    trace.info(msgLoadFeature, featureName(feature));
    switch (feature) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5: {
        int i;
        for (i = 0; i < m_connections.count(); i++) {
            trace.info(msgLoadCheckConnection, m_connections[i]->m_source, m_connections[i]->m_sink);
            if (!m_connections[i]->isFeatureValid(feature))
                m_connections[i]->setProperty(feature);
            m_connections[i]->applyProperty(feature);
        }
        for (i = 0; i < m_channels.count(); i++) {
            CVideoConnection *connection = m_channels[i].connection();
            if (connection)
                m_channels[i].applyFeature(connection, feature, 1);
        }
        break;
    }
    case 8:
        break;
    default:
        trace.error(msgLoadUnhandled, featureName(feature));
        break;
    }
    trace.info(msgLoadFinished);
}
