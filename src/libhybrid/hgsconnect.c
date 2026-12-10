#include "hgsdata.h"

int hgsConnect(void)
{
    char buf[12];
    int *t;

    memset(buf, 0, 12);
    pthread_mutex_lock(hgsMutex);
    if (hgsInit == 0) {
        if (pthread_key_create(&hgsKey, hgsFree) != 0)
            return 1;
        hgsInit = 1;
    }
    pthread_mutex_unlock(hgsMutex);
    t = pthread_getspecific(hgsKey);
    if (t == 0 || *t == -1) {
        t = malloc(4);
        if (t == 0)
            return 6;
        *t = hgsOpen(hgsPath);
        pthread_setspecific(hgsKey, t);
    }
    if (*t == -1)
        return 1;
    if (hgsSend(*t, 0xc00c0506, buf, 12) == 0)
        return 3;
    if (((int *)buf)[0] == 1 && ((int *)buf)[1] == 1)
        return 0;
    return 5;
}

int hgsDisconnect(void)
{
    int *t = pthread_getspecific(hgsKey);

    if (t == 0 || *t == -1)
        return 4;
    if (hgsClose(*t) == 0)
        return 2;
    free(t);
    pthread_setspecific(hgsKey, 0);
    return 0;
}
