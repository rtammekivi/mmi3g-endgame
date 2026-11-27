#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <dirent.h>
#include <dlfcn.h>

#include "aoi_private.h"

struct AOICtrl {
    char *name;
    int32_t n;
    AOInterface_t *interfaces;
    const AOInterface_t *orig;
    char *path;
    void *handle;
    int32_t refcount;
    void *(*init)(AOInterface_t *iface);
    void (*unload)(void);
};

class AOICtrlList {
public:
    AOICtrl **ctrls;
    unsigned n;
    int32_t holdall;
    unsigned size;
    static const int blocksize;

    AOICtrlList() : ctrls(0), n(0), holdall(0), size(0) {}
    ~AOICtrlList() { AOICtrlList_Destructor(); }
    void AOICtrlList_Destructor();
    int AddCtrl(AOICtrl *ctrl, const AOInterface_t *interfaces);
    void FreeCtrl(AOICtrl *ctrl, int unloading);
};

const int AOICtrlList::blocksize = 10;

static AOICtrlList list;

void AOICtrlList::AOICtrlList_Destructor()
{
    AOICtrl *ctrl;

    holdall = 0;
    while (n) {
        ctrl = ctrls[n - 1];
        ctrl->handle = 0;
        if (ctrl->refcount) {
            ctrl->refcount = 1;
            AoRelease(ctrl);
        }
        FreeCtrl(ctrl, 1);
    }
    free(ctrls);
    ctrls = 0;
    size = 0;
}

int AOICtrlList::AddCtrl(AOICtrl *ctrl, const AOInterface_t *interfaces)
{
    AOInterface_t *copy;
    AOICtrl **p;
    int count;

    count = 0;
    while (interfaces[count].name)
        count++;
    ctrl->n = count;
    ctrl->orig = interfaces;
    if (count == 0 || (copy = (AOInterface_t *)calloc(count, sizeof(*copy))) == 0)
        return -1;
    ctrl->interfaces = copy;
    do {
        if ((copy->name = strdup(interfaces->name)) == 0)
            return -2;
        if (strcmp(interfaces->name, "Name") == 0 && interfaces->interface && ctrl->name == 0)
            ctrl->name = strdup((char *)interfaces->interface);
        copy->version = interfaces->version;
        interfaces++;
        copy++;
    } while (--count);
    if (n == size) {
        size = n + blocksize;
        if ((p = (AOICtrl **)realloc(ctrls, size * sizeof(*ctrls))) == 0)
            return -3;
        ctrls = p;
    }
    ctrls[n++] = ctrl;
    return 0;
}

void AOICtrlList::FreeCtrl(AOICtrl *ctrl, int unloading)
{
    AOInterface_t *p;
    unsigned i;

    if (ctrls) {
        for (i = 0; i < n; i++) {
            if (ctrls[i] == ctrl) {
                for (i++; i < n; i++)
                    ctrls[i - 1] = ctrls[i];
                n--;
                break;
            }
        }
    }
    if (ctrl->interfaces) {
        i = ctrl->n;
        p = ctrl->interfaces;
        do {
            free(p->name);
            p++;
        } while (--i);
        free(ctrl->interfaces);
    }
    free(ctrl->path);
    free(ctrl->name);
    if (!unloading && ctrl->handle)
        dlclose(ctrl->handle);
    free(ctrl);
}

static void SetupCtrl(AOICtrl *ctrl)
{
    const AOInterface_t *src;
    AOInterface_t *dst;
    char *name;
    void *iface;
    int c;

    src = ctrl->orig;
    dst = ctrl->interfaces;
    c = ctrl->n;
    ctrl->init = 0;
    ctrl->unload = 0;
    do {
        name = dst->name;
        iface = src->interface;
        if (strcmp(name, "InitializeInterface") == 0)
            ctrl->init = (void *(*)(AOInterface_t *))iface;
        else if (strcmp(name, "Unloading") == 0)
            ctrl->unload = (void (*)(void))iface;
        dst->interface = iface;
        src++;
        dst++;
    } while (--c);
}

const AOICtrl_t *AoAdd(const char *dll)
{
    AOICtrl *ctrl;
    AOInterface_t *interfaces;

    if ((ctrl = (AOICtrl *)calloc(1, sizeof(*ctrl))) == 0) {
        fprintf(stderr, "Couldn't allocate memory for AOICtrl_t.\n");
        return 0;
    }
    if ((ctrl->handle = dlopen(dll, RTLD_LOCAL)) == 0) {
        list.FreeCtrl(ctrl, 0);
        return 0;
    }
    if ((interfaces = (AOInterface_t *)dlsym(ctrl->handle, "interfaces")) == 0) {
        list.FreeCtrl(ctrl, 0);
        return 0;
    }
    if ((ctrl->path = strdup(dll)) == 0) {
        list.FreeCtrl(ctrl, 0);
        return 0;
    }
    if (list.AddCtrl(ctrl, interfaces)) {
        list.FreeCtrl(ctrl, 0);
        return 0;
    }
    if (list.holdall == 0) {
        dlclose(ctrl->handle);
        ctrl->handle = 0;
    } else {
        ctrl->refcount = -1;
        SetupCtrl(ctrl);
    }
    return ctrl;
}

const AOICtrl_t *AoAddStatic(AOInterface_t *interfaces)
{
    AOICtrl *ctrl;
    unsigned i;

    for (i = 0; i < list.n; i++)
        if (list.ctrls[i]->orig == interfaces)
            return 0;
    if ((ctrl = (AOICtrl *)calloc(1, sizeof(*ctrl))) == 0) {
        fprintf(stderr, "Couldn't allocate memory for AOICtrl_t.\n");
        return 0;
    }
    if (list.AddCtrl(ctrl, interfaces)) {
        list.FreeCtrl(ctrl, 0);
        return 0;
    }
    ctrl->refcount = -2;
    SetupCtrl(ctrl);
    return ctrl;
}

int32_t AoAddDirectory(const char *path, const char *pattern)
{
    char buf[120];
    DIR *dir;
    struct dirent *de;
    unsigned i;

    if (path == 0)
        return -1;
    if ((dir = opendir(path)) == 0) {
        fprintf(stderr, "Couldn't open directory '%s'.\n", path);
        return -2;
    }
    while ((de = readdir(dir)) != 0) {
        if (strstr(de->d_name, ".so") && (pattern == 0 || strstr(de->d_name, pattern))) {
            if (snprintf(buf, sizeof(buf), "%s/%s", path, de->d_name) >= (int)sizeof(buf)) {
                fprintf(stderr, "Couldn't add %s\n", de->d_name);
            } else {
                for (i = 0; i < list.n; i++)
                    if (list.ctrls[i]->path && strcmp(list.ctrls[i]->path, buf) == 0)
                        AoRemove(list.ctrls[i]);
                AoAdd(buf);
            }
        }
    }
    closedir(dir);
    return 0;
}

int32_t AoRemove(const AOICtrl_t *cctrl)
{
    AOICtrl *ctrl = (AOICtrl *)cctrl;

    if (ctrl == 0)
        return -1;
    if (ctrl->refcount)
        return ctrl->refcount;
    list.FreeCtrl(ctrl, 0);
    return 0;
}

int32_t AoHold(const AOICtrl_t *cctrl)
{
    AOICtrl *ctrl = (AOICtrl *)cctrl;
    const AOInterface_t *interfaces;

    switch ((unsigned)ctrl->refcount) {
    case 0:
        if ((ctrl->handle = dlopen(ctrl->path, RTLD_LOCAL)) == 0)
            return -1;
        if ((interfaces = (AOInterface_t *)dlsym(ctrl->handle, "interfaces")) == 0)
            return -2;
        ctrl->orig = interfaces;
        SetupCtrl(ctrl);
        ctrl->refcount++;
        break;
    default:
        ctrl->refcount++;
        break;
    case (unsigned)-1:
        ctrl->refcount = 1;
        break;
    case (unsigned)-2:
        break;
    }
    return 0;
}

AOInterface_t *AoGetAOInterface(const AOICtrl_t *cctrl, const int32_t nth)
{
    AOICtrl *ctrl = (AOICtrl *)cctrl;

    if ((unsigned)nth < (unsigned)ctrl->n)
        return &ctrl->interfaces[nth];
    return 0;
}

void *AoGetInterface(const AOICtrl_t *cctrl, const char *ifname, const int32_t minver, const int32_t nth)
{
    AOICtrl *ctrl = (AOICtrl *)cctrl;
    AOInterface_t *i;
    unsigned found;
    int c;

    found = 0;
    if (ifname) {
        c = ctrl->n;
        i = ctrl->interfaces;
        do {
            if (strcmp(i->name, ifname) == 0 && i->version >= minver) {
                if (found == (unsigned)nth) {
                    if (i->interface == 0 && ctrl->init)
                        i->interface = ctrl->init(i);
                    return i->interface;
                }
                found++;
            }
            i++;
        } while (--c);
    } else {
        if ((unsigned)nth < (unsigned)ctrl->n) {
            i = &ctrl->interfaces[nth];
            if (i->interface == 0 && ctrl->init)
                i->interface = ctrl->init(i);
            return i;
        }
    }
    return 0;
}

int32_t AoRelease(const AOICtrl_t *cctrl)
{
    AOICtrl *ctrl = (AOICtrl *)cctrl;
    int32_t r;

    r = ctrl->refcount;
    if (r == 0 || (unsigned)r == ~0U)
        return -1;
    if (r != -2 && (ctrl->refcount = r - 1) == 0) {
        if (list.holdall) {
            ctrl->refcount = -1;
        } else {
            if (ctrl->unload)
                ctrl->unload();
            if (ctrl->handle) {
                dlclose(ctrl->handle);
                ctrl->handle = 0;
            }
        }
    }
    return 0;
}

int32_t AoHoldAll(void)
{
    if (++list.holdall)
        return 0;
    list.holdall--;
    return -1;
}

int32_t AoReleaseAll(void)
{
    AOICtrl **ctrls;
    AOICtrl *ctrl;
    unsigned i;

    if (list.holdall == 0)
        return -1;
    if (--list.holdall == 0) {
        ctrls = list.ctrls;
        for (i = 0; i != list.n;) {
            ctrl = ctrls[i];
            if (ctrl->refcount != -1) {
                i++;
            } else {
                ctrl->refcount = 1;
                AoRelease(ctrl);
                ctrls = list.ctrls;
                i = 0;
            }
        }
    }
    return 0;
}

const AOICtrl_t *AoIterate(const char *iname, const int32_t version, int32_t * const cookie)
{
    AOICtrl *ctrl;
    AOInterface_t *p;
    unsigned i;
    int c;

    for (i = *cookie; i < list.n; i++) {
        ctrl = list.ctrls[i];
        c = ctrl->n;
        p = ctrl->interfaces;
        do {
            if (iname == 0 || (strcmp(p->name, iname) == 0 && p->version >= version)) {
                *cookie = i + 1;
                return ctrl;
            }
            p++;
        } while (--c);
    }
    return 0;
}

const AOICtrl_t *AoIterateHoldGet(const char *iname, const int32_t version, int32_t *cookie, void **iface)
{
    const AOICtrl_t *ctrl;

    if (iname == 0)
        return 0;
    while ((ctrl = AoIterate(iname, version, cookie)) != 0) {
        if (AoHold(ctrl) == 0) {
            if ((*iface = AoGetInterface(ctrl, iname, version, 0)) != 0)
                return ctrl;
            AoRelease(ctrl);
        }
    }
    return 0;
}

static void UnloadHandler(int)
{
    list.AOICtrlList_Destructor();
}

int32_t AoAddUnloadSignal(int sig)
{
    printf("Added signal %d for unloading addons.\n", sig);
    signal(sig, UnloadHandler);
    return 0;
}

const AOICtrl_t *AoFindName(const char *name, const char *oiface, int32_t version)
{
    AOICtrl *ctrl;
    unsigned i;

    for (i = 0; i < list.n; i++) {
        ctrl = list.ctrls[i];
        if (ctrl->name && strcmp(ctrl->name, name) == 0 && AoHold(ctrl) == 0) {
            if (oiface == 0 || AoGetInterface(ctrl, oiface, version, 0))
                return ctrl;
            AoRelease(ctrl);
        }
    }
    return 0;
}
