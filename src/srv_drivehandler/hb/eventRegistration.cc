/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms:  */
class CHBEventListener;
class CHBEventInfo;

void hbRemoveEventListener(const CHBEventInfo *event, CHBEventListener *listener) __asm__("FUN_0804ec74");

extern const CHBEventInfo eventStatusInfo __asm__("d_08080a60");
void removeStatusInfoListener(CHBEventListener *listener) __asm__("FUN_08060e04");

void removeStatusInfoListener(CHBEventListener *listener)
{
    hbRemoveEventListener(&eventStatusInfo, listener);
}

extern const CHBEventInfo eventDiscInfo __asm__("d_08080a50");
void removeDiscInfoListener(CHBEventListener *listener) __asm__("FUN_08060e20");

void removeDiscInfoListener(CHBEventListener *listener)
{
    hbRemoveEventListener(&eventDiscInfo, listener);
}

extern const CHBEventInfo eventDoorInfo __asm__("d_08080a54");
void removeDoorInfoListener(CHBEventListener *listener) __asm__("FUN_08060e58");

void removeDoorInfoListener(CHBEventListener *listener)
{
    hbRemoveEventListener(&eventDoorInfo, listener);
}

extern const CHBEventInfo eventEjectInfo __asm__("d_08080a58");
void removeEjectInfoListener(CHBEventListener *listener) __asm__("FUN_08060e74");

void removeEjectInfoListener(CHBEventListener *listener)
{
    hbRemoveEventListener(&eventEjectInfo, listener);
}

extern const CHBEventInfo eventInsertInfo __asm__("d_08080a48");
void removeInsertInfoListener(CHBEventListener *listener) __asm__("FUN_08060e90");

void removeInsertInfoListener(CHBEventListener *listener)
{
    hbRemoveEventListener(&eventInsertInfo, listener);
}

