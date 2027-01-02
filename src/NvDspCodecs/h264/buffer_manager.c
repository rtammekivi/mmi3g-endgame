#include "h264_buffer_manager.h"

#ifdef H264_MAIN
#define DISPLAYED last_display_order
#else
#define DISPLAYED displayed[0]
#endif

int H264(buffer_acquire)(BufferManager *manager, unsigned char index, unsigned char references)
{
    if (index < manager->count && !manager->in_use[index]) {
        manager->references[index] += references;
        manager->allocated++;
        manager->in_use[index] = 1;
        manager->last = index;
        return 0;
    }
    return -1;
}

int H264(buffer_acquire_field)(BufferManager *manager, unsigned char index, unsigned char references, unsigned char displays,
                               unsigned char field)
{
    if (index < manager->count && !manager->in_use[index]) {
        manager->field_references[index][field] += displays;
        manager->field_displays[index][field] += displays;
        manager->field_in_use[index][field] = 1;
        if (manager->field_in_use[index][0] && manager->field_in_use[index][1])
            H264(buffer_acquire)(manager, index, references);
        return 0;
    }
    return -1;
}

int H264(buffer_release)(BufferManager *manager, unsigned char index)
{
    if (index < manager->count && manager->in_use[index] > 0) {
        if (--manager->references[index] == 0) {
            manager->in_use[index] = 0;
            manager->allocated--;
#ifndef H264_MAIN
            manager->display_order[index] = -1;
#endif
        }
#ifdef H264_MAIN
        manager->next = (manager->count + manager->next + 1) % manager->count;
#endif
        return 0;
    }
    return -1;
}

signed char H264(buffer_release_field)(BufferManager *manager, unsigned char index, unsigned char field)
{
    if (index < manager->count && manager->field_in_use[index][field] > 0) {
        signed char *references = &manager->field_references[index][field];

        --*references;
        if (*references == 0)
            manager->field_in_use[index][field] = 0;
        if (manager->field_references[index][0] == 0 && manager->field_references[index][1] == 0) {
            manager->display_order[index] = -1;
            return H264(buffer_release)(manager, index);
        }
        return 0;
    }
    return -1;
}

void H264(buffer_init)(BufferManager *manager, unsigned char count)
{
    unsigned char i;

    manager->count = count;
    manager->next = count;
    manager->last = -1;
    manager->allocated = 0;
    manager->next_display_order = 0;
    manager->last_display_order = 0;
    manager->displayed[0] = 0;
    manager->displayed[1] = 0;
    manager->field = 0;
    if (count > MAX_BUFFERS)
        printf(H264(buffer_count_error));
    for (i = 0; i < MAX_BUFFERS; i++) {
        manager->references[i] = 0;
        manager->field_references[i][0] = 0;
        manager->field_references[i][1] = 0;
        manager->field_displays[i][0] = 0;
        manager->field_displays[i][1] = 0;
        manager->in_use[i] = 0;
        manager->display_order[i] = -1;
        manager->field_in_use[i][0] = 0;
        manager->field_in_use[i][1] = 0;
    }
    manager->release = H264(buffer_release);
}

void H264(buffer_reset)(BufferManager *manager)
{
    H264(buffer_init)(manager, manager->count);
}

int H264(buffer_count_acquired)(BufferManager *manager)
{
    return manager->allocated;
}

void *H264(buffer_get_free)(BufferManager *manager, unsigned char *index)
{
    unsigned char i;
    signed char best = -1;
    int order = 0x7fffffff;
    int *display_order = manager->display_order;

    for (i = 0; i < manager->count; i++) {
        if (order >= display_order[i] && !manager->references[i] && !manager->in_use[i]) {
            best = i;
            order = display_order[i];
        }
    }
    if (best < 0)
        return NULL;
    if (NULL != manager->copy_buffer)
        manager->copy_buffer(manager->buffers[best]);
    *index = best;
    manager->references[best] = 1;
    return manager->buffers[best];
}

void *H264(buffer_get_display)(BufferManager *manager, unsigned char *index)
{
    unsigned char i;
    int order = manager->DISPLAYED + 1;

    for (i = 0; i < manager->count; i++) {
        if (order == manager->display_order[i]) {
#ifdef H264_MAIN
            *index = i;
            manager->DISPLAYED++;
            manager->display_order[i] = -1;
#else
            manager->DISPLAYED = order;
            manager->display_order[i] = -1;
            *index = i;
#endif
            return manager->buffers[i];
        }
    }
    return NULL;
}

void *H264(buffer_find_next)(BufferManager *manager, unsigned char *index)
{
    unsigned char i = (manager->next + manager->count - 1) % manager->count;

    if (manager->in_use[i] == 1) {
        manager->next = i;
        *index = i;
        return manager->buffers[i];
    }
    return NULL;
}

void *H264(buffer_get)(BufferManager *manager, unsigned char index)
{
    if (index < manager->count) {
        if (!manager->references[index])
            manager->references[index]++;
        return manager->buffers[index];
    }
    return NULL;
}

int H264(buffer_state)(BufferManager *manager, unsigned char index)
{
    if (index < manager->count) {
        if (manager->in_use[index] == 1)
            return 1;
        else if (manager->references[index] == 1)
            return 0;
        else
            return 2;
    }
    return 3;
}

void *H264(buffer_get_display_field)(BufferManager *manager, unsigned char *index, unsigned char *field)
{
    unsigned char i;
    unsigned char next = manager->field ^ 1;
    int order = manager->displayed[next] + 1;

    for (i = 0; i < manager->count; i++) {
        if (order == manager->display_order[i]) {
            unsigned char displays = manager->field_displays[i][next];

            if (displays) {
                displays--;
                manager->field_displays[i][next] = displays;
                if (displays == 0)
                    manager->displayed[next] = order;
                *index = i;
                *field = next;
                manager->field = next;
                return manager->buffers[i];
            }
            order++;
            i = 0;
        }
    }
    return NULL;
}
