#ifndef NDR_CGPSLOG_H
#define NDR_CGPSLOG_H

class CGpsLog {
public:
    static CGpsLog *instance() __asm__("FUN_08062540");
    int write(int a, int b, int time, const void *buf, int n) __asm__("FUN_080632d8");
};

#endif
