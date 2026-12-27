/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKcj=0x08078018 _ZN9CHBStringD1Ev=0x08077774 _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 _ZN15CMapPerspectiveC1Ev=0x08d314ec _ZN15CGMapViewCameraC1Ev=0x08d30aa4 _ZN15CGMapViewCameraC1ERKS_=0x08d30ae8 _ZN9CGMapAreaC1ERKS_=0x08121ba0 _ZNK7CHBListIiEixEi=0x08d454c0 _ZN7CHBListIiEC1Ei=0x08069378 _ZN7CHBListIiED1Ev=0x0804d504 _ZN7CHBListIiE6insertEiiPKi=0x0806bdc8 memcpy=0x08049910 fopen=0x0804b778 fclose=0x0804b98c fread=0x0804b5d4 fwrite=0x0804c5e8 __fpscr_values=0x09a61230 */
#define CGMAPPOSITION_MEMBER_COPY
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#define CHBSTRING_SIZED_CTOR
#include "CGMapViewImpl.h"
#include "CHBTrace.h"

typedef struct CHBFile FILE;

extern "C" {
FILE *fopen(const char *name, const char *mode);
int fclose(FILE *file);
int fread(void *data, int size, int count, FILE *file);
int fwrite(const void *data, int size, int count, FILE *file);
}

template <> const int &CHBList<int>::operator[](int i) const;
template <> CHBList<int>::CHBList(int capacity);
template <> CHBList<int>::~CHBList();
template <> void CHBList<int>::insert(int index, int n, const int *values);

class CHBInputStream {
public:
    virtual void reserved0(); virtual void reserved1(); virtual void reserved2(); virtual void reserved3(); virtual void reserved4();
    virtual int read(void *data, int size);
    int readData(void *data, int size) { return read(data, size); }
};

class CHBOutputStream {
public:
    virtual void reserved0(); virtual void reserved1(); virtual void reserved2(); virtual void reserved3(); virtual void reserved4();
    virtual int write(const void *data, int size);
    int writeData(const void *data, int size) { return write(data, size); }
};

class CHBMemoryStream : public CHBInputStream, public CHBOutputStream {
public:
    CHBMemoryStream();
    ~CHBMemoryStream();
    unsigned available() const { return m_written > m_read ? m_written - m_read : 0; }

private:
    void *m_buffer;
    unsigned m_capacity;
    unsigned m_written;
    unsigned m_read;
};

void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
CHBString &replaceArgument(CHBString &text, const CHBString &value) __asm__("FUN_08078f1c");

extern int messageStep __asm__("d_09a5b020");
extern int messageSeries __asm__("d_09a5b024");
extern const CHBTraceInfo testFeatureTrace __asm__("d_09d0ef20");
extern const char mapViewImplFile[] __asm__("s_098349e0");
extern const char trueText[] __asm__("s_09834d0c");
extern const char falseText[] __asm__("s_09834d14");
extern const char emptyText[] __asm__("s_0983515c");
extern const char featureFormat[] __asm__("s_09835864");
extern const char messagesName[] __asm__("s_09835878");
extern const char firstStep[] __asm__("s_098358a4");
extern const char cameraConfigName[] __asm__("s_098358a8");
extern const char writeMode[] __asm__("s_098358c0");
extern const char readMode[] __asm__("s_098358c4");
extern const char screenshotDisabled[] __asm__("s_098358c8");
extern const char textureBorderMissing[] __asm__("s_098358f8");
extern const char routeMapText[] __asm__("s_0983592c");
extern const char positionMapText[] __asm__("s_09835938");
extern const char freeMapText[] __asm__("s_09835944");
extern const char crosshairMapText[] __asm__("s_0983594c");
extern const char poiMapText[] __asm__("s_0983595c");
extern const char routeScrollMapText[] __asm__("s_09835964");
extern const char unknownModeText[] __asm__("s_09835974");
extern const char availabilityFormat[] __asm__("s_09835980");
extern const char yesText[] __asm__("s_098359b0");
extern const char noText[] __asm__("s_098359b8");
extern const char waitingFormat[] __asm__("s_098359c0");
extern const char mapReadyFormat[] __asm__("s_098359dc");
extern const char visibleFormat[] __asm__("s_098359f4");
extern const char mapModeFormat[] __asm__("s_09835a14");
extern const char separator[] __asm__("s_09835a24");
extern const char carPositionFormat[] __asm__("s_09835a5c");
extern const char matchedPositionFormat[] __asm__("s_09835a84");
extern const char carDirectionFormat[] __asm__("s_09835ab8");
extern const char carUpdatesFormat[] __asm__("s_09835ae8");
extern const char viewportText[] __asm__("s_09835b08");
extern const char isEmptyFormat[] __asm__("s_09835b14");
extern const char originFormat[] __asm__("s_09835b24");
extern const char maximumFormat[] __asm__("s_09835b3c");
extern const char sizeFormat[] __asm__("s_09835b54");
extern const char scaleFormat[] __asm__("s_09835b70");
extern const char rotationFormat[] __asm__("s_09835b80");
extern const char positionFormat[] __asm__("s_09835b90");
extern const char unknownFeature[] __asm__("s_09835bac");

void CGMapViewImpl::requestTestFeature(const int &feature, const CGMapTestParameters &parameters)
{
    enum {
        ToggleTmc = 0,
        FirstTmcMessages = 1,
        NextTmcMessages = 2,
        SaveTmcMessages = 3,
        SaveCameras = 4,
        LoadCameras = 5,
        SaveScreenshot = 6,
        ToggleTextureBorder = 7,
        SetMarkerDensity = 8,
        SetMarkerDistance = 9,
        SetMarkerSize = 10,
        SetMarkerLimit = 11,
        DumpCar = 12,
        SetCarMode = 13,
        DumpState = 14,
        SetTmcMessages = 15,
        ShowMunich = 16,
        DumpStyles = 17,
        ShowPerformance = 20
    };
    enum { BufferSize = 512 };

    CHBTrace trace(&testFeatureTrace);
    trace.info(featureFormat, feature);
    if (!m_server.isConnected())
        hbAssertFailed(1615, mapViewImplFile);
    switch (feature) {
    case ToggleTmc:
        if (!m_tmcLayer)
            hbAssertFailed(1629, mapViewImplFile);
        else
            m_tmcLayer->setEnabled(m_tmcLayer->isEnabled() ^ 1);
        break;
    case FirstTmcMessages: {
        if (parameters.values().count() != 1) {
            hbAssertFailed(1635, mapViewImplFile);
            break;
        }
        if (!m_tmcLayer) {
            hbAssertFailed(1635, mapViewImplFile);
            break;
        }
        CHBString name(messagesName);
        messageSeries = parameters.values()[0];
        char series = messageSeries + '0';
        replaceArgument(name, CHBString(&series, 1));
        replaceArgument(name, CHBString(firstStep));
        messageStep = 0;
        m_tmcLayer->readMessages(name);
        break;
    }
    case SaveTmcMessages: {
        if (!m_tmcLayer) {
            hbAssertFailed(1647, mapViewImplFile);
            break;
        }
        CHBString name(messagesName);
        char series = '0';
        char step = messageStep % 10 + '0';
        replaceArgument(name, CHBString(&series, 1));
        replaceArgument(name, CHBString(&step, 1));
        m_tmcLayer->writeMessages(name);
        messageStep++;
        break;
    }
    case NextTmcMessages: {
        if (parameters.values().count() != 1) {
            hbAssertFailed(1661, mapViewImplFile);
            break;
        }
        if (!m_tmcLayer) {
            hbAssertFailed(1661, mapViewImplFile);
            break;
        }
        CHBString name(messagesName);
        messageStep += parameters.values()[0];
        char series = messageSeries + '0';
        char step = messageStep + '0';
        replaceArgument(name, CHBString(&series, 1));
        replaceArgument(name, CHBString(&step, 1));
        m_tmcLayer->readMessages(name);
        break;
    }
    case SaveCameras: {
        if (parameters.values().count() != 1) {
            hbAssertFailed(1675, mapViewImplFile);
            break;
        }
        CHBString name;
        if (name.format(cameraConfigName, parameters.values()[0])) {
            FILE *file = fopen(name.c_str(), writeMode);
            if (file) {
                if (m_perspectives) {
                    requestStorePerspective();
                    CHBMemoryStream stream;
                    m_perspectives->write(stream);
                    while (stream.available()) {
                        char buffer[BufferSize];
                        const int size = stream.readData(buffer, BufferSize);
                        fwrite(buffer, 1, size, file);
                    }
                    fclose(file);
                }
            }
        }
        break;
    }
    case LoadCameras: {
        if (parameters.values().count() != 1) {
            hbAssertFailed(1708, mapViewImplFile);
            break;
        }
        CHBString name;
        if (name.format(cameraConfigName, parameters.values()[0])) {
            FILE *file = fopen(name.c_str(), readMode);
            if (file) {
                if (m_perspectives) {
                    char buffer[BufferSize];
                    int size = fread(buffer, 1, BufferSize, file);
                    CHBMemoryStream stream;
                    while (size) {
                        stream.writeData(buffer, size);
                        size = fread(buffer, 1, BufferSize, file);
                    }
                    fclose(file);
                    m_perspectives->read(stream);
                }
            }
            m_view->updatePerspective();
            m_view->setPerspective(CMapPerspective());
        }
        break;
    }
    case SaveScreenshot:
        hbCheckFailed(1744, mapViewImplFile, screenshotDisabled);
        break;
    case SetMarkerDensity:
        if (parameters.values().count() != 1) {
            hbAssertFailed(1748, mapViewImplFile);
            break;
        }
        {
            const int &value = parameters.values()[0];
            m_view->setMarkerDensity(value);
        }
        break;
    case SetMarkerDistance:
        if (parameters.values().count() != 1) {
            hbAssertFailed(1755, mapViewImplFile);
            break;
        }
        {
            const int &value = parameters.values()[0];
            m_view->setMarkerDistance(value);
        }
        break;
    case SetMarkerSize:
        if (parameters.values().count() != 1) {
            hbAssertFailed(1762, mapViewImplFile);
            break;
        }
        {
            const int &value = parameters.values()[0];
            m_view->setMarkerSize(value);
        }
        break;
    case SetMarkerLimit:
        if (parameters.values().count() != 1) {
            hbAssertFailed(1769, mapViewImplFile);
            break;
        }
        {
            const int &value = parameters.values()[0];
            m_view->setMarkerLimit(value);
        }
        break;
    case ToggleTextureBorder:
        trace.error(textureBorderMissing);
        break;
    case SetCarMode:
        if (m_follower) {
            const int &mode = parameters.values()[0];
            m_follower->setTestMode(mode);
        }
        break;
    case DumpCar:
        if (m_view->carTracker())
            m_view->carTracker()->dump();
        break;
    case DumpState:
        if (m_follower) {
            CGCarPosition car(m_view->carPosition());
            CGMapViewCamera camera(m_view->currentCamera());
            CGMapArea viewport(m_view->projection().viewport());
            CHBString mode(emptyText);
            switch (m_viewMode) {
            case 0:
                mode = CHBString(routeMapText);
                break;
            case 1:
                mode = CHBString(positionMapText);
                break;
            case 2:
                mode = CHBString(freeMapText);
                break;
            case 3:
                mode = CHBString(crosshairMapText);
                break;
            case 4:
                mode = CHBString(poiMapText);
                break;
            case 5:
                mode = CHBString(routeScrollMapText);
                break;
            default:
                mode = CHBString(unknownModeText);
                break;
            }
            trace.info(availabilityFormat, !m_view->isMapDataMissing() ? trueText : falseText,
                       !m_view->isWindowManagerMissing() ? trueText : falseText, m_view->styles().isLoaded() ? trueText : falseText);
            trace.info(waitingFormat, m_view->isWaitingForMapData() ? yesText : noText);
            trace.info(mapReadyFormat, m_isMapAvailable == 1 ? yesText : noText);
            trace.info(visibleFormat, m_isShown == 1 ? yesText : noText);
            trace.info(mapModeFormat, mode.c_str());
            trace.info(separator);
            trace.info(carPositionFormat, car.m_road.m_offset, car.m_road.m_direction);
            trace.info(matchedPositionFormat, car.m_car.m_x, car.m_car.m_y);
            trace.info(carDirectionFormat, car.m_direction);
            trace.info(carUpdatesFormat, car.m_counter);
            trace.info(separator);
            trace.info(viewportText);
            trace.info(isEmptyFormat, viewport.extent().isEmpty() ? yesText : noText);
            trace.info(originFormat, viewport.origin().x(), viewport.origin().y());
            trace.info(maximumFormat, viewport.origin().x() + viewport.extent().x(), viewport.origin().y() + viewport.extent().y());
            trace.info(sizeFormat, viewport.extent().x(), viewport.extent().y());
            trace.info(scaleFormat, camera.m_scale);
            trace.info(rotationFormat, (short)camera.m_rotation);
            trace.info(positionFormat, camera.center().x(), camera.center().y());
        }
        break;
    case SetTmcMessages:
        if (m_tmcLayer) {
            CHBList<int> ids(parameters.values().count());
            for (int i = 0; i < parameters.values().count(); i++) {
                int id = parameters.values()[i];
                ids.insert(ids.count(), 1, &id);
            }
            m_tmcLayer->setMessages(ids);
        }
        break;
    case ShowMunich: {
        CGMapViewCamera camera;
        camera.m_center.m_x = 750000.0;
        camera.m_center.m_y = 5500000.0;
        camera.m_rotation = 0;
        camera.m_scale = 10000.0f;
        m_view->transitionTo(camera);
        break;
    }
    case DumpStyles: {
        int level = 0;
        if (parameters.values().count() == 1)
            level = parameters.values()[0];
        CGMapView &view = *m_view;
        if (level == 1)
            view.traceSelection();
        else
            view.styles().dump(level);
        break;
    }
    case ShowPerformance:
        if (!m_performanceDisplay || parameters.values().count() != 1) {
            hbAssertFailed(1948, mapViewImplFile);
            break;
        }
        {
            const bool isVisible = parameters.values()[0] != 0;
            m_performanceDisplay->setVisible(isVisible);
        }
        break;
    default:
        trace.info(unknownFeature);
        break;
    }
}
