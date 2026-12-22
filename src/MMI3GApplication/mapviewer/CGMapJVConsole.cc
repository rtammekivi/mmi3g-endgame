/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CHBString.h"

class CGMapViewerJVProxy;
class CParameterInfo;
class CRequestInfo;

static const float FixedUnit = 1.0f / 65536.0f;

enum { AxisX, AxisY, AxisZ };

void getArgInt(const CRequestInfo *request, const CParameterInfo *parameter, int *value) __asm__("FUN_0807c07c");
void getArgString(const CRequestInfo *request, const CParameterInfo *parameter, CHBString *value) __asm__("FUN_0807c09c");
CGMapViewerJVProxy *getMapViewerJVProxy(const char *roleName) __asm__("FUN_08d245d8");
void setDemoByFilename(CGMapViewerJVProxy *proxy, const CHBString &filename) __asm__("FUN_08d247e4");
void setRotation(CGMapViewerJVProxy *proxy, const int &axis, float angle) __asm__("FUN_08d24828");
void setScale(CGMapViewerJVProxy *proxy, float scale) __asm__("FUN_08d2486c");
void setTranslation(CGMapViewerJVProxy *proxy, float x, float y) __asm__("FUN_08d248a4");

extern const char s_roleName[] __asm__("s_093e0554");
extern const CRequestInfo requestInfoMapViewerJVSetAngle __asm__("d_09a6c3dc");
extern const CParameterInfo parameterInfoMapViewerJVSetAngleAngle __asm__("d_09a6c3cc");
extern const CRequestInfo requestInfoMapViewerJVSetCameraPos __asm__("d_09a6c3a8");
extern const CParameterInfo parameterInfoMapViewerJVSetCameraPosX __asm__("d_09a6c398");
extern const CParameterInfo parameterInfoMapViewerJVSetCameraPosY __asm__("d_09a6c388");
extern const CParameterInfo parameterInfoMapViewerJVSetCameraPosZ __asm__("d_09a6c378");
extern const CRequestInfo requestInfoMapViewerJVSetScale __asm__("d_09a6c354");
extern const CParameterInfo parameterInfoMapViewerJVSetScaleScale __asm__("d_09a6c344");
extern const CRequestInfo requestInfoMapViewerJVDemo __asm__("d_09a6c320");
extern const CParameterInfo parameterInfoMapViewerJVDemoFilename __asm__("d_09a6c310");
extern const CParameterInfo parameterInfoMapViewerJVDemoRoleName __asm__("d_09a6c300");

extern const CRequestInfo requestInfoMapViewerJVPlotIZ __asm__("d_09a6c5f8");
extern const CParameterInfo parameterInfoMapViewerJVPlotIZFolder __asm__("d_09a6c5e8");
extern const CParameterInfo parameterInfoMapViewerJVPlotIZState __asm__("d_09a6c5d8");
extern CHBString plotFolder __asm__("d_09a6c614");
extern int isPlotEnabled __asm__("d_09a318f8");

int handleMapViewerJVSetAngle() __asm__("FUN_080ba3e4");
int handleMapViewerJVSetCameraPos() __asm__("FUN_080ba458");
int handleMapViewerJVSetScale() __asm__("FUN_080ba518");
int handleMapViewerJVDemo() __asm__("FUN_080ba584");
int handleMapViewerJVPlotIZ() __asm__("FUN_080c0788");

int handleMapViewerJVSetAngle()
{
    int angle = 0;
    getArgInt(&requestInfoMapViewerJVSetAngle, &parameterInfoMapViewerJVSetAngleAngle, &angle);
    CGMapViewerJVProxy *proxy = getMapViewerJVProxy(s_roleName);
    if (proxy)
        setRotation(proxy, AxisX, angle * FixedUnit);
    return 0;
}

int handleMapViewerJVSetCameraPos()
{
    int x = 0;
    int y = 0;
    int z = 0;
    getArgInt(&requestInfoMapViewerJVSetCameraPos, &parameterInfoMapViewerJVSetCameraPosX, &x);
    getArgInt(&requestInfoMapViewerJVSetCameraPos, &parameterInfoMapViewerJVSetCameraPosY, &y);
    getArgInt(&requestInfoMapViewerJVSetCameraPos, &parameterInfoMapViewerJVSetCameraPosZ, &z);
    CGMapViewerJVProxy *proxy = getMapViewerJVProxy(s_roleName);
    if (proxy) {
        setTranslation(proxy, x * FixedUnit, y * FixedUnit);
        setRotation(proxy, AxisZ, z * FixedUnit);
    }
    return 0;
}

int handleMapViewerJVSetScale()
{
    int scale = 0;
    getArgInt(&requestInfoMapViewerJVSetScale, &parameterInfoMapViewerJVSetScaleScale, &scale);
    CGMapViewerJVProxy *proxy = getMapViewerJVProxy(s_roleName);
    if (proxy)
        setScale(proxy, scale * FixedUnit);
    return 0;
}

int handleMapViewerJVDemo()
{
    CHBString roleName;
    getArgString(&requestInfoMapViewerJVDemo, &parameterInfoMapViewerJVDemoRoleName, &roleName);
    if (roleName.isEmpty())
        roleName = CHBString(s_roleName);
    CGMapViewerJVProxy *proxy = getMapViewerJVProxy(roleName.c_str());
    if (proxy) {
        CHBString filename;
        getArgString(&requestInfoMapViewerJVDemo, &parameterInfoMapViewerJVDemoFilename, &filename);
        setDemoByFilename(proxy, filename);
    }
    return 0;
}

int handleMapViewerJVPlotIZ()
{
    int state = 0;
    getArgString(&requestInfoMapViewerJVPlotIZ, &parameterInfoMapViewerJVPlotIZFolder, &plotFolder);
    getArgInt(&requestInfoMapViewerJVPlotIZ, &parameterInfoMapViewerJVPlotIZState, &state);
    isPlotEnabled = state != 0;
    return 0;
}
