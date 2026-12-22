/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN20CVideoConnectionListC1Ev=0x08429bd8 _ZN20CVideoConnectionListD1Ev=0x0805f374 */
#include "CVideoManager.h"

extern const char msgSetDeInterlacing[] __asm__("s_09512238");
extern const char msgSetVideoStandard[] __asm__("s_095122ec");
extern const char msgSetVideoStandardInvalid[] __asm__("s_0951226c");
extern const char msgSetFeature[] __asm__("s_09512320");
extern const char msgSetFeatureInvalid[] __asm__("s_09512354");
extern const char msgChangeFeatureInvalid[] __asm__("s_09512390");
extern const char deInterlacingUnknown[] __asm__("s_095121f4");
extern const char deInterlacingBob[] __asm__("s_09512218");
extern const char deInterlacingWeave[] __asm__("s_09512220");
extern const char deInterlacingOddOnly[] __asm__("s_0951222c");
extern const char videoStandardUnknown[] __asm__("s_095122b0");
extern const char videoStandardPal[] __asm__("s_095122d4");
extern const char videoStandardNtsc[] __asm__("s_095122e0");

static inline const char *deInterlacingName(int mode)
{
    const char *name = deInterlacingUnknown;
    switch (mode) {
    case 0:
        name = deInterlacingBob;
        break;
    case 1:
        name = deInterlacingWeave;
        break;
    case 2:
        name = deInterlacingOddOnly;
        break;
    }
    return name;
}

static inline const char *videoStandardName(int standard)
{
    const char *name = videoStandardUnknown;
    switch (standard) {
    case 0:
        name = videoStandardPal;
        break;
    case 1:
        name = videoStandardNtsc;
        break;
    }
    return name;
}

void CVideoManager::requestSetDeInterlacing(const unsigned char &source, const unsigned char &sink, const int &mode)
{
    CHBTrace trace(&traceVideoManagerRequest);
    trace.info(msgSetDeInterlacing, source, sink, deInterlacingName(mode));
    if (source && sink) {
        CVideoConnectionList connections;
        findConnections(source, sink, connections);
        for (int i = 0; i < connections.count(); i++) {
            connections[i]->setDeInterlacing(mode);
            CVideoChannel *target = findChannel(connections[i]->m_sink);
            if (target) {
                CVideoConnection *connection = connections[i];
                int feature = FEATURE_DEINTERLACING;
                target->applyFeature(connection, feature, 1);
            }
        }
    } else {
        trace.error(msgSetVideoStandardInvalid);
        m_stub->responseSetFeature(source, sink, VIDEO_REQUEST_FAILED);
    }
}

void CVideoManager::requestSetVideoStandard(const unsigned char &source, const unsigned char &sink, const int &standard)
{
    CHBTrace trace(&traceVideoManagerRequest);
    trace.info(msgSetVideoStandard, source, sink, videoStandardName(standard));
    if (source && sink) {
        CVideoConnectionList connections;
        findConnections(source, sink, connections);
        for (int i = 0; i < connections.count(); i++) {
            connections[i]->setVideoStandard(standard);
            CVideoChannel *target = findChannel(connections[i]->m_sink);
            if (target) {
                CVideoConnection *connection = connections[i];
                int feature = FEATURE_VIDEO_STANDARD;
                target->applyFeature(connection, feature, 1);
            }
        }
    } else {
        trace.error(msgSetVideoStandardInvalid);
        m_stub->responseSetFeature(source, sink, VIDEO_REQUEST_FAILED);
    }
}

void CVideoManager::requestSetFeature(const unsigned char &source, const unsigned char &sink, const int &feature, const signed char &value)
{
    CHBTrace trace(&traceVideoManagerRequest);
    trace.info(msgSetFeature, source, sink, featureName(feature), value);
    if (source && sink) {
        CVideoConnectionList connections;
        findConnections(source, sink, connections);
        for (int i = 0; i < connections.count(); i++) {
            connections[i]->setFeature(feature, value);
            CVideoChannel *target = findChannel(connections[i]->m_sink);
            if (target)
                target->applyFeature(connections[i], feature, 1);
        }
    } else {
        trace.error(msgSetFeatureInvalid);
        m_stub->responseSetFeature(source, sink, VIDEO_REQUEST_FAILED);
    }
}

void CVideoManager::requestChangeFeature(const unsigned char &source, const unsigned char &sink, const int &feature, const short &step)
{
    CHBTrace trace(&traceVideoManagerRequest);
    if (source && sink) {
        CVideoConnectionList connections;
        findConnections(source, sink, connections);
        for (int i = 0; i < connections.count(); i++) {
            connections[i]->changeFeature(feature, step);
            CVideoChannel *target = findChannel(connections[i]->m_sink);
            if (target)
                target->applyFeature(connections[i], feature, 1);
        }
    } else {
        trace.error(msgChangeFeatureInvalid);
        m_stub->responseSetFeature(source, sink, VIDEO_REQUEST_FAILED);
    }
}
