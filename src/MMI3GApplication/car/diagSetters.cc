/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct SDiag {
    int pad[5];
    int handle;
    int enabled;
    int connected;
};
int resolveDiag(int handle) __asm__("FUN_091e43c6");
bool setOnOff(int target, bool on) __asm__("FUN_08847ab0");
int setLevel3(int target, int level) __asm__("FUN_08847a58");
void commitDiag(int target, int a, int b) __asm__("FUN_08c5c738");
void applyOnOff4(SDiag *self, int on) __asm__("FUN_0884992c");
void applyLevel3(SDiag *self, int on) __asm__("FUN_08849990");
int setLevel17(int target, int level) __asm__("FUN_08847f28");
int setLevel43(int target, int level) __asm__("FUN_08848818");
void applyLevel17(SDiag *self, int on) __asm__("FUN_08849a54");
void applyLevel43(SDiag *self, int on) __asm__("FUN_08849bb4");

void applyOnOff4(SDiag *self, int on)
{
    if (self->enabled == 1 && self->connected == 1) {
        setOnOff(resolveDiag(self->handle), on);
        commitDiag(resolveDiag(self->handle), 0, 4);
    }
}

void applyLevel3(SDiag *self, int on)
{
    if (self->enabled == 1 && self->connected == 1) {
        setLevel3(resolveDiag(self->handle), on ? 2 : 0);
        commitDiag(resolveDiag(self->handle), 0, 3);
    }
}

void applyLevel17(SDiag *self, int on)
{
    if (self->enabled == 1 && self->connected == 1) {
        setLevel17(resolveDiag(self->handle), on ? 2 : 0);
        commitDiag(resolveDiag(self->handle), 0, 17);
    }
}

void applyLevel43(SDiag *self, int on)
{
    if (self->enabled == 1 && self->connected == 1) {
        setLevel43(resolveDiag(self->handle), on ? 2 : 0);
        commitDiag(resolveDiag(self->handle), 0, 43);
    }
}
