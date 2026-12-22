#include "layermanager.h"

void triggerUpdate(void)
{
    pthread_mutex_lock(&updateMutex);
    updateState = 2;
    pthread_cond_signal(&updateCondition);
    pthread_mutex_unlock(&updateMutex);
}
