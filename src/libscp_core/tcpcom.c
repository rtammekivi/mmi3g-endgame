#include "scp.h"

int StarRec_PAL_SocketInitImplementation(void);
int StarRec_PAL_SocketDeInitImplementation(void);
int StarRec_PAL_SocketCreateServer(void **sock, unsigned short port);
int StarRec_PAL_SocketCreateClient(void **sock);
int StarRec_PAL_SocketAcceptConnection(void *server, void **client);
int StarRec_PAL_SocketConnect(void *sock, const char *host, unsigned short port);
int StarRec_PAL_SocketClose(void **sock);
int StarRec_PAL_SocketWrite(void *sock, const void *buf, unsigned int len, unsigned int *written);
int StarRec_PAL_SocketRead(void *sock, void *buf, unsigned int len, unsigned int *got);

typedef struct TcpCfg {
    const char *host;
    int port;
} TcpCfg;

typedef struct Tcp {
    const char *host;
    int port;
    void *server;
    StarRec_PAL_Sema sema;
    void *client;
    int started;
    int connected;
    int err;
} Tcp;

typedef struct TcpIf {
    int (*start)(struct TcpIf *h);
    int (*close)(struct TcpIf *h);
    int (*connect)(struct TcpIf *h);
    int (*accept)(struct TcpIf *h);
    int (*read)(struct TcpIf *h, void *buf, unsigned int len, unsigned int *got);
    int (*write)(struct TcpIf *h, const void *buf, unsigned int len);
    int (*getError)(struct TcpIf *h, int *err);
    Tcp *data;
} TcpIf;

static int sTcp_Start(TcpIf *h);
static int sTcp_StartServer(TcpIf *h);
static int sTcp_Close(TcpIf *h);
static int sTcp_Connect(TcpIf *h);
static int sTcp_Accept(TcpIf *h);
static int sTcp_AcceptNew(TcpIf *h);
static int sTcp_Read(TcpIf *h, void *buf, unsigned int len, unsigned int *got);
static int sTcp_Write(TcpIf *h, const void *buf, unsigned int len);
static int sTcp_GetError(TcpIf *h, int *err);

static void sTcp_SetError(Tcp *t, int err)
{
    if (t != NULL)
        t->err = err;
}

int TcpCom_Init(TcpIf **out, TcpCfg *cfg)
{
    int ret;
    Tcp *t;
    TcpIf *h;
    int err;

    if (out == NULL) {
        ret = 3;
    } else if (cfg == NULL) {
        ret = 4;
    } else {
        TcpCfg *c = cfg;

        if (c->port <= 0) {
            ret = 4;
        } else {
            t = internStarRec_PAL_malloc(32);
            if (t == NULL) {
                ret = 6;
            } else {
                t->started = 0;
                t->connected = 0;
                t->host = c->host;
                t->server = NULL;
                t->client = NULL;
                t->port = c->port;
                t->err = 0;
                h = internStarRec_PAL_malloc(32);
                *out = h;
                if (h == NULL) {
                    internStarRec_PAL_free(t);
                    ret = 6;
                } else {
                    h->data = t;
                    h->start = sTcp_Start;
                    h->close = sTcp_Close;
                    h->connect = sTcp_Connect;
                    h->read = sTcp_Read;
                    h->write = sTcp_Write;
                    h->accept = sTcp_Accept;
                    h->getError = sTcp_GetError;
                    __asm__ ("" : : "r" (c));
                    err = StarRec_PAL_SocketInitImplementation();
                    if (err != 0) {
                        sTcp_SetError(t, err);
                        ret = 5;
                    } else if (StarRec_PAL_SemaInit(&t->sema, 1) != 0) {
                        ret = 5;
                    } else {
                        ret = 0;
                    }
                }
            }
        }
    }
    return ret;
}

int TcpCom_InitServer(TcpIf **out, TcpCfg *cfg)
{
    int ret;

    if (out == NULL) {
        ret = 3;
    } else if (cfg == NULL) {
        ret = 4;
    } else {
        ret = TcpCom_Init(out, cfg);
        if (ret == 0) {
            (*out)->start = sTcp_StartServer;
            (*out)->accept = sTcp_AcceptNew;
        }
    }
    return ret;
}

static int sTcp_GetError(TcpIf *h, int *err)
{
    int ret;

    if (h == NULL) {
        ret = 3;
    } else if (err == NULL) {
        ret = 4;
    } else {
        ret = 0;
        *err = h->data->err;
    }
    return ret;
}

static Tcp *sTcp_Get(TcpIf *h)
{
    Tcp *ret = NULL;
    Tcp *t;

    if (h != NULL) {
        t = h->data;
        if (t != NULL) {
            t->err = t == NULL;
            ret = t;
        }
    }
    return ret;
}

static int sTcp_Close(TcpIf *h)
{
    int ret;
    int err;
    Tcp *t = sTcp_Get(h);

    if (t == NULL) {
        ret = 3;
    } else {
        err = StarRec_PAL_SemaWait(t->sema);
        if (err != 0) {
            ret = 5;
        } else {
            if (t->client != NULL)
                StarRec_PAL_SocketClose(&t->client);
            if (t->server != NULL) {
                StarRec_PAL_SocketClose(&t->server);
                t->server = NULL;
            }
            if (StarRec_PAL_SemaSignal(t->sema) != 0) {
                ret = 5;
            } else {
                t->connected = 0;
                t->started = 0;
                ret = 0;
            }
        }
    }
    return ret;
}

int TcpCom_DeInit(TcpIf **hp)
{
    int ret;
    Tcp *t;
    int err;

    if (hp == NULL)
        return 3;
    t = sTcp_Get(*hp);
    if (t == NULL)
        return 3;
    ret = sTcp_Close(*hp);
    if (t->sema != NULL)
        StarRec_PAL_SemaDeInit(&t->sema);
    internStarRec_PAL_free(t);
    internStarRec_PAL_free(*hp);
    *hp = NULL;
    err = StarRec_PAL_SocketDeInitImplementation();
    if (err != 0) {
        sTcp_SetError(t, err);
        ret = 5;
    }
    return ret;
}

static int sTcp_Accept(TcpIf *h)
{
    int ret;
    int err;
    Tcp *t = sTcp_Get(h);

    if (t == NULL) {
        ret = 3;
    } else if (t->started == 0) {
        ret = 1;
    } else if (t->connected == 1) {
        ret = 0;
    } else {
        err = StarRec_PAL_SocketCreateServer(&t->server, t->port);
        if (err != 0) {
            sTcp_SetError(t, err);
            ret = 5;
        } else {
            err = StarRec_PAL_SocketAcceptConnection(t->server, &t->client);
            if (err != 0) {
                sTcp_SetError(t, err);
                ret = 5;
            } else if (StarRec_PAL_SemaWait(t->sema) != 0) {
                ret = 5;
            } else {
                if (t->server != NULL) {
                    StarRec_PAL_SocketClose(&t->server);
                    t->server = NULL;
                }
                if (StarRec_PAL_SemaSignal(t->sema) != 0) {
                    ret = 5;
                } else {
                    t->connected = 1;
                    ret = 0;
                }
            }
        }
    }
    return ret;
}

static int sTcp_Write(TcpIf *h, const void *buf, unsigned int len)
{
    int ret;
    int err;
    unsigned int written = 0;
    Tcp *t = sTcp_Get(h);

    if (t == NULL) {
        ret = 3;
    } else if (buf == NULL) {
        ret = 4;
    } else if (t->connected == 0) {
        ret = 2;
    } else if (len == 0) {
        ret = 0;
    } else {
        err = StarRec_PAL_SocketWrite(t->client, buf, len, &written);
        if (err != 0 || len != written) {
            sTcp_SetError(t, err);
            ret = 5;
        } else {
            ret = 0;
        }
    }
    return ret;
}

static int sTcp_Read(TcpIf *h, void *buf, unsigned int len, unsigned int *got)
{
    int ret;
    int err;
    Tcp *t = sTcp_Get(h);

    if (t == NULL) {
        ret = 3;
    } else if (buf == NULL || len == 0) {
        ret = 4;
    } else if (t->connected == 0) {
        ret = 2;
    } else {
        err = StarRec_PAL_SocketRead(t->client, buf, len, got);
        if (err != 0) {
            sTcp_SetError(t, err);
            ret = 5;
        } else {
            ret = 0;
        }
    }
    return ret;
}

static int sTcp_Connect(TcpIf *h)
{
    int ret;
    int err;
    Tcp *t = sTcp_Get(h);

    if (t == NULL) {
        ret = 3;
    } else if (t->started == 0) {
        ret = 1;
    } else if (t->connected == 1) {
        ret = 0;
    } else if (t->host == NULL) {
        ret = 5;
    } else {
        err = StarRec_PAL_SocketCreateClient(&t->client);
        if (err != 0) {
            sTcp_SetError(t, err);
            ret = 5;
        } else {
            err = StarRec_PAL_SocketConnect(t->client, t->host, t->port);
            if (err != 0) {
                sTcp_SetError(t, err);
                StarRec_PAL_SocketClose(&t->client);
                ret = 5;
            } else {
                t->connected = 1;
                ret = 0;
            }
        }
    }
    return ret;
}

static int sTcp_Start(TcpIf *h)
{
    int ret;
    Tcp *t = sTcp_Get(h);

    if (t == NULL) {
        ret = 3;
    } else if (t->started == 1) {
        ret = 0;
    } else {
        t->started = 1;
        ret = 0;
    }
    return ret;
}

static int sTcp_StartServer(TcpIf *h)
{
    int ret;
    int err;
    Tcp *t = sTcp_Get(h);

    if (t == NULL) {
        ret = 3;
    } else if (t->started == 1) {
        ret = 0;
    } else {
        err = StarRec_PAL_SocketCreateServer(&t->server, t->port);
        if (err != 0) {
            sTcp_SetError(t, err);
            ret = 5;
        } else {
            t->started = 1;
            ret = 0;
        }
    }
    return ret;
}

static int sTcp_AcceptNew(TcpIf *h)
{
    int ret;
    int err;
    Tcp *t = sTcp_Get(h);

    if (t == NULL) {
        ret = 3;
    } else if (t->started == 0) {
        ret = 1;
    } else if (t->connected == 1) {
        ret = 0;
    } else {
        err = StarRec_PAL_SocketAcceptConnection(t->server, &t->client);
        if (err != 0) {
            sTcp_SetError(t, err);
            ret = 5;
        } else if (StarRec_PAL_SemaWait(t->sema) != 0) {
            ret = 5;
        } else {
            if (t->server != NULL) {
                StarRec_PAL_SocketClose(&t->server);
                t->server = NULL;
            }
            if (StarRec_PAL_SemaSignal(t->sema) != 0) {
                ret = 5;
            } else {
                t->connected = 1;
                ret = 0;
            }
        }
    }
    return ret;
}
