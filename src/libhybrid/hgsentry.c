#include "hgsdata.h"

int hgfInit(void)
{
    return hgsConnect();
}

int hgfDone(void)
{
    return hgsDisconnect();
}

int hgsAttach(void)
{
    return hgsConnect();
}

int hgsDetach(void)
{
    return hgsDisconnect();
}

int hgfSurfaceCreate(int a, int b, int c, int d)
{
    int m[5];
    int *t;

    t = pthread_getspecific(hgsKey);
    m[0] = a;
    m[1] = b;
    m[2] = c;
    m[3] = d;
    m[4] = 0;
    if (t == 0 || *t == -1)
        return 4;
    if (hgsSend(*t, 0xc0140500, m, 20) == 0)
        return 3;
    if (m[4] == 0)
        return 7;
    return 0;
}
