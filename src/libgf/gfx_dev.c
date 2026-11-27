#include "gf_priv.h"

unsigned _gf_get_disp_format(gf_format_t format, unsigned *sfmt, unsigned *lfmt)
{
    unsigned surface_format = 0;
    unsigned layer_format = 0;
    unsigned invalid = 0;

    switch (format) {
    case GF_FORMAT_BYTE:
        surface_format = DISP_SURFACE_FORMAT_BYTES;
        layer_format = DISP_LAYER_FORMAT_BYTES;
        break;
    case GF_FORMAT_PAL8:
        surface_format = DISP_SURFACE_FORMAT_PAL8;
        layer_format = DISP_LAYER_FORMAT_PAL8;
        break;
    case GF_FORMAT_PKLE_ARGB1555:
    case GF_FORMAT_PKBE_ARGB1555:
    case GF_FORMAT_ARGB1555:
        surface_format = DISP_SURFACE_FORMAT_ARGB1555;
        layer_format = DISP_LAYER_FORMAT_ARGB1555;
        break;
    case GF_FORMAT_PKLE_RGB565:
    case GF_FORMAT_PKBE_RGB565:
    case GF_FORMAT_RGB565:
        surface_format = DISP_SURFACE_FORMAT_RGB565;
        layer_format = DISP_LAYER_FORMAT_RGB565;
        break;
    case GF_FORMAT_BGR888:
        surface_format = DISP_SURFACE_FORMAT_RGB888;
        layer_format = DISP_LAYER_FORMAT_RGB888;
        break;
    case GF_FORMAT_BGRA8888:
        surface_format = DISP_SURFACE_FORMAT_ARGB8888;
        layer_format = DISP_LAYER_FORMAT_ARGB8888;
        break;
    case GF_FORMAT_PKLE_YUV_UYVY:
    case GF_FORMAT_PKBE_YUV_UYVY:
    case GF_FORMAT_PACK_YUV_UYVY:
        surface_format = DISP_SURFACE_FORMAT_PACK_YUV_UYVY;
        layer_format = DISP_LAYER_FORMAT_UYVY;
        break;
    case GF_FORMAT_PKLE_YUV_YUY2:
    case GF_FORMAT_PKBE_YUV_YUY2:
    case GF_FORMAT_PACK_YUV_YUY2:
        surface_format = DISP_SURFACE_FORMAT_PACK_YUV_YUY2;
        layer_format = DISP_LAYER_FORMAT_YUY2;
        break;
    case GF_FORMAT_PKLE_YUV_YVYU:
    case GF_FORMAT_PKBE_YUV_YVYU:
    case GF_FORMAT_PACK_YUV_YVYU:
        surface_format = DISP_SURFACE_FORMAT_PACK_YUV_YVYU;
        layer_format = DISP_LAYER_FORMAT_YVYU;
        break;
    case GF_FORMAT_PKLE_YUV_V422:
    case GF_FORMAT_PKBE_YUV_V422:
    case GF_FORMAT_PACK_YUV_V422:
        surface_format = DISP_SURFACE_FORMAT_PACK_YUV_V422;
        layer_format = DISP_LAYER_FORMAT_V422;
        break;
    case GF_FORMAT_PLANAR_YUV_YV12:
        surface_format = DISP_SURFACE_FORMAT_BYTES;
        layer_format = DISP_LAYER_FORMAT_YV12;
        break;
    case GF_FORMAT_PLANAR_YUV_YUV420:
        surface_format = DISP_SURFACE_FORMAT_BYTES;
        layer_format = DISP_LAYER_FORMAT_YUV420;
        break;
    case GF_FORMAT_PLANAR_YUV_YVU9:
        surface_format = DISP_SURFACE_FORMAT_BYTES;
        layer_format = DISP_LAYER_FORMAT_YVU9;
        break;
    default:
        invalid |= 3;
        break;
    }

    if (sfmt == NULL)
        invalid &= ~2;
    else if (!(invalid & 2))
        *sfmt = surface_format;
    if (lfmt == NULL)
        invalid &= ~1;
    else if (!(invalid & 1))
        *lfmt = layer_format;
    return invalid;
}

gf_format_t _gf_get_format(unsigned sfmt)
{
    switch (sfmt) {
    case DISP_SURFACE_FORMAT_BYTES:
        return GF_FORMAT_BYTE;
    case DISP_SURFACE_FORMAT_PAL8:
    case DISP_LAYER_FORMAT_PAL8:
        return GF_FORMAT_PAL8;
    case DISP_SURFACE_FORMAT_ARGB1555:
    case DISP_LAYER_FORMAT_ARGB1555:
        return GF_FORMAT_ARGB1555;
    case DISP_SURFACE_FORMAT_RGB565:
    case DISP_LAYER_FORMAT_RGB565:
        return GF_FORMAT_RGB565;
    case DISP_SURFACE_FORMAT_RGB888:
    case DISP_LAYER_FORMAT_RGB888:
        return GF_FORMAT_BGR888;
    case DISP_SURFACE_FORMAT_ARGB8888:
    case DISP_LAYER_FORMAT_ARGB8888:
        return GF_FORMAT_BGRA8888;
    case DISP_SURFACE_FORMAT_PACK_YUV_UYVY:
    case DISP_LAYER_FORMAT_UYVY:
        return GF_FORMAT_PACK_YUV_UYVY;
    case DISP_SURFACE_FORMAT_PACK_YUV_YUY2:
    case DISP_LAYER_FORMAT_YUY2:
        return GF_FORMAT_PACK_YUV_YUY2;
    case DISP_SURFACE_FORMAT_PACK_YUV_YVYU:
    case DISP_LAYER_FORMAT_YVYU:
        return GF_FORMAT_PACK_YUV_YVYU;
    case DISP_SURFACE_FORMAT_PACK_YUV_V422:
    case DISP_LAYER_FORMAT_V422:
        return GF_FORMAT_PACK_YUV_V422;
    case DISP_LAYER_FORMAT_YV12:
        return GF_FORMAT_PLANAR_YUV_YV12;
    case DISP_LAYER_FORMAT_YUV420:
        return GF_FORMAT_PLANAR_YUV_YUV420;
    case DISP_LAYER_FORMAT_YVU9:
        return GF_FORMAT_PLANAR_YUV_YVU9;
    default:
        return 0;
    }
}

static int _gf_thread_init(gf_dev_t gdev)
{
    if (gdev->need_io_privity)
        return ThreadCtl(_NTO_TCTL_IO, 0);
    return 0;
}

static void open_hook_modules(gf_dev_t gdev)
{
    char *names;
    char *p;
    int i;

    if (gdev->hook_names == NULL || *gdev->hook_names == '\0')
        return;

    names = strdup(gdev->hook_names);
    p = names;
    gdev->nhooks = 1;
    while ((p = strchr(p, ',')) != NULL) {
        gdev->nhooks++;
        *p++ = '\0';
    }

    gdev->hooks = malloc(gdev->nhooks * sizeof(void *));
    gdev->adapter.hook_context = calloc(gdev->nhooks, sizeof(void *));

    p = names;
    for (i = 0; i < gdev->nhooks; i++) {
        gdev->hooks[i] = dlopen(p, 0);
        p += strlen(p) + 1;
        if (gdev->hooks[i] == NULL)
            break;
    }
    gdev->nhooks = i;
    gdev->adapter.hook_index = i - 1;
    free(names);
}

static void close_hook_modules(gf_dev_t gdev)
{
    int i;

    i = 0;
    while (i < gdev->nhooks)
        dlclose(gdev->hooks[i++]);
    free(gdev->hooks);
    free(gdev->adapter.hook_context);
    gdev->nhooks = gdev->adapter.hook_index = 0;
}

static int dev_register(gf_dev_t gdev)
{
    char *dll_path;
    void *dll;
    get_miscfuncs_t get_miscfuncs;
    get_contextfuncs_t get_contextfuncs;
    get_rendfuncs_t get_rendfuncs;
    get_miscfuncs_t hook_miscfuncs;
    get_contextfuncs_t hook_contextfuncs;
    get_rendfuncs_t hook_rendfuncs;
    int err;

    if ((err = iod_register(gdev, &dll_path, &gdev->dll_options, &gdev->hook_names)) != GF_ERR_OK)
        return err;

    dll = gdev->dll = dlopen(dll_path, 0);
    if (dll == NULL)
        goto fail_dlopen;

    open_hook_modules(gdev);

    if ((get_miscfuncs = dlsym(dll, "devg_get_miscfuncs")) == NULL ||
        (gdev->get_corefuncs = dlsym(dll, "devg_get_corefuncs")) == NULL ||
        (get_contextfuncs = dlsym(dll, "devg_get_contextfuncs")) == NULL ||
        pthread_mutex_lock(gdev->shmem) != EOK)
        goto fail_dll;

    if (get_miscfuncs(&gdev->adapter, &gdev->miscfuncs, sizeof gdev->miscfuncs) == -1 ||
        get_contextfuncs(&gdev->adapter, &gdev->contextfuncs, sizeof gdev->contextfuncs) == -1 ||
        _gf_thread_init(gdev) == -1 ||
        gdev->miscfuncs.init(&gdev->adapter, gdev->regions) == -1)
        goto fail_init;

    for (gdev->adapter.hook_index = 0; gdev->adapter.hook_index < gdev->nhooks; gdev->adapter.hook_index++) {
        if ((hook_miscfuncs = dlsym(gdev->hooks[gdev->adapter.hook_index], "devg_hook_miscfuncs")) != NULL)
            hook_miscfuncs(&gdev->adapter, &gdev->miscfuncs, sizeof gdev->miscfuncs);
        if ((hook_contextfuncs = dlsym(gdev->hooks[gdev->adapter.hook_index], "devg_hook_contextfuncs")) != NULL)
            hook_contextfuncs(&gdev->adapter, &gdev->contextfuncs, sizeof gdev->contextfuncs);
    }
    gdev->adapter.hook_index = gdev->nhooks - 1;

    gdev->miscfuncs.get_contextfuncs_sw(&gdev->adapter, &gdev->contextfuncs_sw, sizeof gdev->contextfuncs_sw);

    if ((get_rendfuncs = dlsym(dll, "devg_get_rendfuncs")) != NULL &&
        get_rendfuncs(&gdev->adapter, &gdev->rendfuncs, sizeof gdev->rendfuncs) != -1) {
        for (gdev->adapter.hook_index = 0; gdev->adapter.hook_index < gdev->nhooks; gdev->adapter.hook_index++) {
            if ((hook_rendfuncs = dlsym(gdev->hooks[gdev->adapter.hook_index], "devg_hook_rendfuncs")) != NULL)
                hook_rendfuncs(&gdev->adapter, &gdev->rendfuncs, sizeof gdev->rendfuncs);
        }
        gdev->adapter.hook_index = gdev->nhooks - 1;
        gdev->render_ctx = gdev->rendfuncs.init(&gdev->adapter, gdev->dll_options);
    }

    pthread_mutex_unlock(gdev->shmem);
    return GF_ERR_OK;

fail_init:
    err = _gf_thread_init(gdev) == -1 ? GF_ERR_THREAD : GF_ERR_DLL;
    pthread_mutex_unlock(gdev->shmem);
    goto fail_hooks;
fail_dll:
    err = GF_ERR_DLL;
fail_hooks:
    close_hook_modules(gdev);
    dlclose(dll);
    goto fail_register;
fail_dlopen:
    err = GF_ERR_DLL;
fail_register:
    iod_unregister(gdev);
    return err;
}

int gf_dev_attach(gf_dev_t *pgdev, const char *name, gf_dev_info_t *info)
{
    char path[PATH_MAX];
    disp_module_info_t modinfo;
    struct dirent *entry;
    struct dirent *ent;
    unsigned ndisplays;
    unsigned index;
    DIR *dir;
    gf_dev_t gdev;
    int fd;
    int err = GF_ERR_OK;

    if (name < "") {
        ent = NULL;
        entry = alloca(sizeof(struct dirent) + NAME_MAX + 1);
        if (entry == NULL)
            return GF_ERR_MEM;
        if ((dir = opendir("/dev/io-display")) == NULL)
            return GF_ERR_IODISPLAY;
        for (index = (unsigned)name; readdir_r(dir, entry, &ent) == EOK && ent != NULL && index != 0; index--)
            ;
        closedir(dir);
        if (ent == NULL)
            return GF_ERR_NODEV;
        name = ent->d_name;
    }
    if (*name == '\0')
        return GF_ERR_NODEV;

    sprintf(path, "/dev/io-display/%s", name);
    if ((gdev = calloc(1, sizeof *gdev)) == NULL)
        return GF_ERR_MEM;

    if (pthread_key_create(&gdev->error_key, NULL) != EOK)
        goto fail_key;
    if ((gdev->fd = open(path, O_RDONLY)) == -1)
        goto fail_open;

    sprintf(path, "/ctl-%s", name);
    if ((fd = shm_open(path, O_RDWR, 0600)) == -1)
        goto fail_shm;
    gdev->shmem_size = lseek(fd, 0, SEEK_END);
    lseek(fd, 0, SEEK_SET);
    gdev->shmem = mmap(NULL, gdev->shmem_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    close(fd);
    if (gdev->shmem == MAP_FAILED)
        goto fail_shm;

    gdev->adapter.shmem = (char *)gdev->shmem + 0x100;
    gdev->adapter.callback = _gf_driver_callback;
    gdev->adapter.callback_handle = gdev;

    if ((err = dev_register(gdev)) != GF_ERR_OK)
        goto fail_fd;
    if ((err = iod_query(gdev->fd, &ndisplays)) != GF_ERR_OK)
        goto fail_register;

    gdev->info.ndisplays = ndisplays;
    gdev->miscfuncs.module_info(&gdev->adapter, &modinfo);
    gdev->info.description = modinfo.description;
    if (info != NULL)
        *info = gdev->info;
    *pgdev = gdev;
    gdev->pid = getpid();
    if (pthread_mutex_init(&gdev->mutex, NULL) == EOK)
        return GF_ERR_OK;
    err = GF_ERR_MEM;

fail_register:
    iod_unregister(gdev);
    munmap(gdev->shmem, gdev->shmem_size);
    goto fail_fd;
fail_shm:
    err = GF_ERR_SHMEM;
fail_fd:
    close(gdev->fd);
    goto fail_free;
fail_open:
    err = GF_ERR_NODEV;
fail_free:
    pthread_key_delete(gdev->error_key);
    free(gdev);
    goto out;
fail_key:
    err = GF_ERR_MEM;
out:
    return err;
}

int gf_dev_register_thread(gf_dev_t gdev)
{
    return _gf_thread_init(gdev) == 0 ? GF_ERR_OK : GF_ERR_THREAD;
}

void gf_dev_detach(gf_dev_t gdev)
{
    gf_surface_t surface;
    gf_display_t display;
    gf_vcap_t vcap;
    gf_corefuncs_t *cf;

    pthread_mutex_destroy(&gdev->mutex);
    while ((surface = gdev->surfaces) != NULL) {
        gdev->surfaces = surface->next;
        _gf_surface_free(surface);
    }
    while ((display = gdev->displays) != NULL) {
        gdev->displays = display->next;
        _gf_display_detach(display);
    }
    while ((vcap = gdev->vcaps) != NULL) {
        gdev->vcaps = vcap->next;
        _gf_vcap_detach(vcap);
    }
    if (gdev->miscfuncs.fini != NULL)
        gdev->miscfuncs.fini(&gdev->adapter);
    close_hook_modules(gdev);
    dlclose(gdev->dll);
    iod_unregister(gdev);
    close(gdev->fd);
    while ((cf = gdev->corefuncs) != NULL) {
        gdev->corefuncs = cf->next;
        free(cf);
    }
    if (gdev->render_dll != NULL)
        dlclose(gdev->render_dll);
    if (gdev->shmem != NULL)
        munmap(gdev->shmem, gdev->shmem_size);
    pthread_key_delete(gdev->error_key);
    free(gdev);
}

int _gf_dev_get_corefuncs(gf_dev_t gdev, unsigned pixel_format, disp_draw_corefuncs_t **hw,
                          disp_draw_corefuncs_t **sw)
{
    gf_corefuncs_t *cf;
    get_corefuncs_t hook_corefuncs;
    int err = GF_ERR_OK;

    if (pthread_mutex_lock(&gdev->mutex) != EOK)
        return GF_ERR_MEM;

    for (cf = gdev->corefuncs; cf != NULL && cf->pixel_format != pixel_format; cf = cf->next)
        ;
    if (cf == NULL) {
        if ((cf = malloc(sizeof *cf)) != NULL) {
            if (gdev->get_corefuncs(&gdev->adapter, pixel_format, &cf->hw, sizeof cf->hw) != -1) {
                for (gdev->adapter.hook_index = 0; gdev->adapter.hook_index < gdev->nhooks;
                     gdev->adapter.hook_index++) {
                    if ((hook_corefuncs = dlsym(gdev->hooks[gdev->adapter.hook_index], "devg_hook_corefuncs")) != NULL)
                        hook_corefuncs(&gdev->adapter, pixel_format, &cf->hw, sizeof cf->hw);
                }
                gdev->adapter.hook_index = gdev->nhooks - 1;
                gdev->miscfuncs.get_corefuncs_sw(&gdev->adapter, pixel_format, &cf->sw, sizeof cf->sw);
                cf->sw.wait_idle = cf->hw.wait_idle;
                cf->pixel_format = pixel_format;
                cf->next = gdev->corefuncs;
                gdev->corefuncs = cf;
            } else {
                err = GF_ERR_PARM;
                free(cf);
            }
        } else
            err = GF_ERR_MEM;
    }
    if (err == GF_ERR_OK) {
        *hw = &cf->hw;
        *sw = &cf->sw;
    }
    pthread_mutex_unlock(&gdev->mutex);
    return err;
}

void _gf_dev_set_error(gf_dev_t gdev, int err)
{
    pthread_setspecific(gdev->error_key, (void *)err);
}

int gf_dev_get_error(gf_dev_t gdev)
{
    int err;

    err = (int)pthread_getspecific(gdev->error_key);
    pthread_setspecific(gdev->error_key, NULL);
    return err;
}

int gf_dev_get_meminfo(gf_dev_t gdev, gf_dev_meminfo_t *info)
{
    return gdev->fd == -1 ? GF_ERR_NODEV : iod_mem_info(gdev->fd, &info->total_mem, &info->free_mem);
}
