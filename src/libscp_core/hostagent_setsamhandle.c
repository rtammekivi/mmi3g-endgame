#include "scp.h"

typedef struct HostAgentData {
    int a0[3];
    void *samHandle;
} HostAgentData;

typedef struct HostAgent {
    int a0[4];
    HostAgentData *data;
} HostAgent;

int HostAgent_SetSamHandle(HostAgent *agent, void *handle)
{
    int ret = 0;

    if (agent == NULL) {
        ret = 2;
    } else if (agent->data == NULL) {
        ret = 2;
    } else {
        agent->data->samHandle = handle;
    }
    return ret;
}
