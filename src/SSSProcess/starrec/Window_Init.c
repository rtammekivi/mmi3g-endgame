/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

void Window_Init(struct Window *window)
{
    window->start = window->left + window->width + window->right;
    window->last = window->left + window->width - 1;
    window->end = window->start + window->tail;
    window->pos = window->end;
    window->limit = window->end + 1;
}

