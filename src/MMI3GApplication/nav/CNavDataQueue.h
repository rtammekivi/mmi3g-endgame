#ifndef CNAVDATAQUEUE_H
#define CNAVDATAQUEUE_H

class CNavDataQueue {
public:
    void *reserve(unsigned size) __asm__("FUN_081fb790");
    int commit(unsigned size) __asm__("FUN_081fbdb8");
};

CNavDataQueue *toNavCoreQueue() __asm__("FUN_081fc0e4");
CNavDataQueue *toGRMQueue() __asm__("FUN_081fc10c");

#endif
