#include "gf_priv.h"

#define VCAP_DIRTY_ENABLE 0x0001
#define VCAP_DIRTY_INPUT_DIMENSIONS 0x0002
#define VCAP_DIRTY_INPUT_VIEWPORT 0x0004
#define VCAP_DIRTY_OUTPUT_DIMENSIONS 0x0008
#define VCAP_DIRTY_BRIGHTNESS 0x0010
#define VCAP_DIRTY_CONTRAST 0x0020
#define VCAP_DIRTY_SATURATION 0x0040
#define VCAP_DIRTY_FLAGS 0x0080
#define VCAP_DIRTY_INPUT_SOURCE 0x0100
#define VCAP_DIRTY_LAYER 0x0200
#define VCAP_DIRTY_SYNC 0x0400

int gf_vcap_attach(gf_vcap_t *pvcap, gf_dev_t gdev, int index)
{
    int err = GF_ERR_MEM;
    gf_vcap_t vcap;

    if (pthread_mutex_lock(&gdev->mutex) == EOK) {
        if ((vcap = calloc(1, sizeof *vcap)) != NULL) {
            vcap->next = gdev->vcaps;
            gdev->vcaps = vcap;
            vcap->gdev = gdev;
            vcap->index = index;
            *pvcap = vcap;
            err = GF_ERR_OK;
        }
        pthread_mutex_unlock(&gdev->mutex);
    }
    if (err != GF_ERR_OK)
        _gf_dev_set_error(gdev, err);
    return err;
}

void _gf_vcap_detach(gf_vcap_t vcap)
{
    free(vcap);
}

void gf_vcap_detach(gf_vcap_t vcap)
{
    gf_dev_t gdev = vcap->gdev;
    gf_vcap_t prev;

    if (pthread_mutex_lock(&gdev->mutex) == EOK) {
        if (vcap == gdev->vcaps)
            gdev->vcaps = vcap->next;
        else {
            for (prev = gdev->vcaps; prev->next != prev; prev = prev->next)
                ;
            prev->next = vcap->next;
        }
        _gf_vcap_detach(vcap);
        pthread_mutex_unlock(&gdev->mutex);
    }
}

void gf_vcap_enable(gf_vcap_t vcap)
{
    vcap->state.enabled = 1;
    vcap->state.dirty |= VCAP_DIRTY_ENABLE;
}

void gf_vcap_disable(gf_vcap_t vcap)
{
    vcap->state.enabled = 0;
    vcap->state.dirty |= VCAP_DIRTY_ENABLE;
}

void gf_vcap_set_input_source(gf_vcap_t vcap, int source)
{
    vcap->state.input_source = source;
    vcap->state.dirty |= VCAP_DIRTY_INPUT_SOURCE;
}

void gf_vcap_set_input_dimensions(gf_vcap_t vcap, int w, int h)
{
    vcap->state.input_w = w;
    vcap->state.input_h = h;
    vcap->state.dirty |= VCAP_DIRTY_INPUT_DIMENSIONS;
}

void gf_vcap_set_input_viewport(gf_vcap_t vcap, int x1, int y1, int x2, int y2)
{
    vcap->state.input_x1 = x1;
    vcap->state.input_y1 = y1;
    vcap->state.input_x2 = x2;
    vcap->state.input_y2 = y2;
    vcap->state.dirty |= VCAP_DIRTY_INPUT_VIEWPORT;
}

void gf_vcap_set_output_dimensions(gf_vcap_t vcap, int w, int h)
{
    vcap->state.output_w = w;
    vcap->state.output_h = h;
    vcap->state.dirty |= VCAP_DIRTY_OUTPUT_DIMENSIONS;
}

void gf_vcap_set_brightness(gf_vcap_t vcap, int brightness)
{
    vcap->state.brightness = brightness;
    vcap->state.dirty |= VCAP_DIRTY_BRIGHTNESS;
}

void gf_vcap_set_contrast(gf_vcap_t vcap, int contrast)
{
    vcap->state.contrast = contrast;
    vcap->state.dirty |= VCAP_DIRTY_CONTRAST;
}

void gf_vcap_set_saturation(gf_vcap_t vcap, int saturation)
{
    vcap->state.saturation = saturation;
    vcap->state.dirty |= VCAP_DIRTY_SATURATION;
}

void gf_vcap_bind_to_layer(gf_vcap_t vcap, gf_layer_t layer)
{
    gf_display_t display = layer->display;

    if (layer == NULL) {
        vcap->state.display = -1;
        vcap->state.layer = -1;
    } else {
        vcap->state.display = display->index;
        vcap->state.layer = layer->index;
    }
    vcap->state.dirty |= VCAP_DIRTY_LAYER;
}

void gf_vcap_set_flags(gf_vcap_t vcap, unsigned flags)
{
    vcap->state.flags = flags;
    vcap->state.dirty |= VCAP_DIRTY_FLAGS;
}

void gf_vcap_set_sync_values(gf_vcap_t vcap, int h_total, int h_sync, int v_total, int v_sync)
{
    vcap->state.h_total = h_total;
    vcap->state.h_sync = h_sync;
    vcap->state.v_total = v_total;
    vcap->state.v_sync = v_sync;
    vcap->state.dirty |= VCAP_DIRTY_SYNC;
}

int gf_vcap_update(gf_vcap_t vcap, unsigned flags)
{
    int err = GF_ERR_OK;
    gf_dev_t gdev = vcap->gdev;

    if (vcap->state.dirty) {
        if ((err = iod_vcap_update(gdev->fd, vcap->index, &vcap->state, !(flags & GF_VCAP_UPDATE_NO_WAIT_IDLE))) !=
            GF_ERR_OK)
            _gf_dev_set_error(gdev, err);
        vcap->state.dirty = 0;
    }
    return err;
}
