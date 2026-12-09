#include "scp.h"

typedef struct SpeechApiServerData {
    int a0[6];
    void *router;
} SpeechApiServerData;

typedef struct SpeechApiServer {
    int a0[4];
    SpeechApiServerData *data;
} SpeechApiServer;

int SpeechApiServer_SetRouter(SpeechApiServer *server, void *router)
{
    int ret = 0;

    if (server == NULL) {
        ret = 2;
    } else if (server->data == NULL) {
        ret = 2;
    } else {
        server->data->router = router;
    }
    return ret;
}
