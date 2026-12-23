/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 _Znwj=0x0807e738 _ZN24CHBSyncRoutingTestClientC1Ev=0x08dd4f64 */
#include "CHBMOSTInformation.h"

class CParameterInfo;
class CRequestInfo;

void getArgString(const CRequestInfo *request, const CParameterInfo *parameter, CHBString *value) __asm__("FUN_0807c09c");
void getArgStream(const CRequestInfo *request, const CParameterInfo *parameter, CHBMessageStream *value) __asm__("FUN_0807c0dc");

void *operator new(unsigned size) throw();

class CHBSyncRoutingTestClient {
public:
    CHBSyncRoutingTestClient();
    static CHBSyncRoutingTestClient *&instance()
    {
        if (!s_instance)
            s_instance = new CHBSyncRoutingTestClient;
        return s_instance;
    }
    int initResource(const CHBString &handle, const CHBMessageStream &channels,
                      const CHBMessageStream &details = CHBMessageStream()) __asm__("FUN_08dd48d4");
    int deinitResource(const CHBString &handle) __asm__("FUN_08dd491c");

private:
    static CHBSyncRoutingTestClient *s_instance __asm__("d_09a5b098");
    int m_0[7];
};

extern const CRequestInfo requestInfoSyncInitResource __asm__("d_09d0fc2c");
extern const CParameterInfo parameterInfoSyncInitResourceHandle __asm__("d_09d0fc1c");
extern const CParameterInfo parameterInfoSyncInitResourceChannels __asm__("d_09d0fc0c");
extern const CRequestInfo requestInfoSyncDeinitResource __asm__("d_09d0fbf0");
extern const CParameterInfo parameterInfoSyncDeinitResourceHandle __asm__("d_09d0fbe0");

int handleSyncInitResource() __asm__("FUN_08dd5000");
int handleSyncDeinitResource() __asm__("FUN_08dd50bc");

int handleSyncInitResource()
{
    CHBString handle;
    CHBMessageStream channels;
    getArgString(&requestInfoSyncInitResource, &parameterInfoSyncInitResourceHandle, &handle);
    getArgStream(&requestInfoSyncInitResource, &parameterInfoSyncInitResourceChannels, &channels);
    CHBSyncRoutingTestClient *&client = CHBSyncRoutingTestClient::instance();
    client->initResource(handle, channels);
    return 0;
}

int handleSyncDeinitResource()
{
    CHBString handle;
    getArgString(&requestInfoSyncDeinitResource, &parameterInfoSyncDeinitResourceHandle, &handle);
    CHBSyncRoutingTestClient::instance()->deinitResource(handle);
    return 0;
}
