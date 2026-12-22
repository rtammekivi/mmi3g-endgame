#include <stddef.h>
#include <stdlib.h>
#include "device.h"

int add_area(area_t *area, uint32_t base, uint32_t size)
{
    int ret = -1;
    area_t *new;

    if (area != NULL) {
        new = malloc(sizeof(*new));
        if (new != NULL) {
            new->base = base;
            new->size = size;
            new->vaddr = 0;
            new->next = NULL;
            while (area->next != NULL)
                area = area->next;
            area->next = new;
            ret = 0;
        }
    }
    return ret;
}
