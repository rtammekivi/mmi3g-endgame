/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 fopen=0x0804b778 fscanf=0x0804976c fprintf=0x0804a7f0 fclose=0x0804b98c printf=0x08048fc4 _ZN15CGMapViewCameraC1Ev=0x08d30aa4 _Znwj=0x0807e738 _ZN19CGMapViewportWriterC1EPKc=0x08d40150 _ZN26CGMapViewAttributeListenerC1EPKci=0x08d40094 _ZN19CGMapViewScreenRectC1ERK14CGMapViewPointRK13CGMapViewSize=0x080bc2a0 */
#pragma interface
#include "CGMapViewCommands.h"

void *operator new(unsigned size) throw();

struct FILE;

extern "C" {
FILE *fopen(const char *path, const char *mode);
int fscanf(FILE *file, const char *format, ...);
int fprintf(FILE *file, const char *format, ...);
int fclose(FILE *file);
int printf(const char *format, ...);
}

extern CMapViewerRequest saveMapViewportRequest __asm__("d_09d0e02c");
extern const CMapViewerParameter saveMapViewportRoleName __asm__("d_09d0e01c");
extern const CMapViewerResult saveMapViewportResult __asm__("d_09d0e014");
extern CMapViewerRequest readMapViewportRequest __asm__("d_09d0dfb4");
extern const CMapViewerParameter readMapViewportRoleName __asm__("d_09d0dfa4");
extern const CMapViewerParameter readMapViewportDataSetNr __asm__("d_09d0df94");
extern const CMapViewerResult readMapViewportResult __asm__("d_09d0df8c");
extern CMapViewerRequest showAttributeEventsRequest __asm__("d_09d0d9ac");
extern const CMapViewerParameter showAttributeEventsRoleName __asm__("d_09d0d99c");
extern const CMapViewerResult showAttributeEventsResult __asm__("d_09d0d994");
extern CMapViewerRequest setScreenViewportRequest __asm__("d_09d0e204");
extern const CMapViewerParameter setScreenViewportRoleName __asm__("d_09d0e1f4");
extern const CMapViewerParameter setScreenViewportX __asm__("d_09d0e1e4");
extern const CMapViewerParameter setScreenViewportY __asm__("d_09d0e1d4");
extern const CMapViewerParameter setScreenViewportWidth __asm__("d_09d0e1c4");
extern const CMapViewerParameter setScreenViewportHeight __asm__("d_09d0e1b4");
extern const CMapViewerResult setScreenViewportResult __asm__("d_09d0e1ac");
extern const char textViewportFile[] __asm__("s_09835160");
extern const char textAppendMode[] __asm__("s_09835180");
extern const char textViewportFormat[] __asm__("s_09835184");
extern const char textWriteError[] __asm__("s_0983519c");
extern const char textLineFormat[] __asm__("s_0983511c");
extern const char textFloatFormat[] __asm__("s_09835204");
extern const char textIntFormat[] __asm__("s_09835208");
extern const char textReadError[] __asm__("s_0983520c");
extern const char textSourceFile[] __asm__("s_098349e0");

void assertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CGMapViewClient {
public:
    virtual ~CGMapViewClient();
    virtual void processEvent(const void *event);

private:
    int m_4[3];
};

class CGMapViewportWriter : public CGMapViewClient {
public:
    CGMapViewportWriter(const char *roleName);
    virtual void onCamera(const CGMapViewCamera &camera) __asm__("FUN_08d401fc");
    void requestCamera()
    {
        if (m_view == 0)
            assertFailed(1747, textSourceFile);
        else
            m_view->requestCamera(this);
    }

    int m_16;
    CGMapViewProxy *m_view;
    int m_24;
};

class CGMapViewAttributeListener : public CGMapViewClient {
public:
    CGMapViewAttributeListener(const char *roleName, int isEnabled);

private:
    int m_16;
};

void CGMapViewportWriter::onCamera(const CGMapViewCamera &camera)
{
    FILE *file = fopen(textViewportFile, textAppendMode);
    if (file) {
        fprintf(file, textViewportFormat, camera.m_x, camera.m_y, camera.m_rotation, camera.m_scale);
        fclose(file);
    } else {
        printf(textWriteError);
    }
    delete this;
}

int handleSaveMapViewport() __asm__("FUN_08d424cc");

int handleSaveMapViewport()
{
    CHBString roleName;
    saveMapViewportRequest.argument(saveMapViewportRoleName, roleName);
    if (CGMapViewProxy::find(roleName.c_str())) {
        CGMapViewportWriter *writer = new CGMapViewportWriter(roleName.c_str());
        writer->requestCamera();
        saveMapViewportRequest.setResult(saveMapViewportResult, CHBString(textOk));
    } else {
        saveMapViewportRequest.setResult(saveMapViewportResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleReadMapViewport() __asm__("FUN_08d42680");

int handleReadMapViewport()
{
    CHBString roleName;
    int dataSet = 0;
    readMapViewportRequest.argument(readMapViewportRoleName, roleName);
    readMapViewportRequest.argument(readMapViewportDataSetNr, dataSet);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        FILE *file = fopen(textViewportFile, textAppendMode);
        if (file) {
            char line[1024];
            for (int i = 0; i < dataSet * 5; i++)
                fscanf(file, textLineFormat, line);
            CGMapViewCamera camera;
            float value = 0;
            fscanf(file, textLineFormat, line);
            fscanf(file, textFloatFormat, &value);
            camera.m_x = value;
            fscanf(file, textFloatFormat, &value);
            camera.m_y = value;
            int rotation;
            fscanf(file, textIntFormat, &rotation);
            camera.m_rotation = rotation;
            fscanf(file, textFloatFormat, &camera.m_scale);
            fclose(file);
            view->setCamera(camera);
            readMapViewportRequest.setResult(readMapViewportResult, CHBString(textOk));
        } else {
            readMapViewportRequest.setResult(readMapViewportResult, CHBString(textReadError));
        }
    } else {
        readMapViewportRequest.setResult(readMapViewportResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleShowAttributeEvents(int isEnabled) __asm__("FUN_08d43734");

int handleShowAttributeEvents(int isEnabled)
{
    CHBString roleName;
    showAttributeEventsRequest.argument(showAttributeEventsRoleName, roleName);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        new CGMapViewAttributeListener(roleName.c_str(), isEnabled != 0);
        showAttributeEventsRequest.setResult(showAttributeEventsResult, CHBString(textOk));
    } else {
        showAttributeEventsRequest.setResult(showAttributeEventsResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleSetScreenViewport() __asm__("FUN_08d46ec4");

int handleSetScreenViewport()
{
    CHBString roleName;
    setScreenViewportRequest.argument(setScreenViewportRoleName, roleName);
    int x;
    setScreenViewportRequest.argument(setScreenViewportX, x);
    int y;
    setScreenViewportRequest.argument(setScreenViewportY, y);
    int width;
    setScreenViewportRequest.argument(setScreenViewportWidth, width);
    int height;
    setScreenViewportRequest.argument(setScreenViewportHeight, height);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->setScreenViewport(CGMapViewScreenRect(CGMapViewPoint(x, y), CGMapViewSize(width, height)));
        setScreenViewportRequest.setResult(setScreenViewportResult, CHBString(textOk));
    } else {
        setScreenViewportRequest.setResult(setScreenViewportResult, CHBString(textWrongRoleName));
    }
    return 0;
}
