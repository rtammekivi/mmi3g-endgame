/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */

class CHBEventName {
public:
    void construct(const char *name) __asm__("FUN_08084e20");
    void destroy() __asm__("FUN_08084e30");
};

class CHBEventCreator {
public:
    void construct(const char *name, void *(*create)()) __asm__("FUN_0807c900");
    void destroy() __asm__("FUN_0807c94c");
};

class CGHydraVersion {
public:
    void construct(int major, int minor) __asm__("FUN_08084d62");
    void destroy() __asm__("FUN_08084da2");
};

extern CHBEventName taskEvent __asm__("d_09a6bcbc");
extern const char nameOfTaskEvent[] __asm__("s_093ddabc");
extern CHBEventName resourceCheckEvent __asm__("d_09a6bcc0");
extern const char nameOfResourceCheckEvent[] __asm__("s_093ddcbc");
extern CHBEventName layerEvent __asm__("d_09a6bcc4");
extern const char nameOfLayerEvent[] __asm__("s_093de3b8");
extern CHBEventName gHydraInterfaceNotificationEvent __asm__("d_09d0af48");
extern const char nameOfGHydraInterfaceNotificationEvent[] __asm__("s_0980ac20");
extern CHBEventName responseEvent __asm__("d_09d0af58");
extern const char nameOfResponseEvent[] __asm__("s_0980ac94");
extern CHBEventCreator responseEventCreator __asm__("d_09d0af4c");
void *createResponseEvent() __asm__("FUN_08c8b184");
extern CHBEventName requestEvent __asm__("d_09d0af68");
extern const char nameOfRequestEvent[] __asm__("s_0980acfc");
extern CHBEventCreator requestEventCreator __asm__("d_09d0af5c");
void *createRequestEvent() __asm__("FUN_08c8bac0");
extern CGHydraVersion clientVersion __asm__("d_09d0af1c");
extern CGHydraVersion serverVersion __asm__("d_09d0af22");

void staticInitGHydraTaskEvent(int initialize, int priority) __asm__("FUN_080b3b3c");

void staticInitGHydraTaskEvent(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        taskEvent.construct(nameOfTaskEvent);
    if (int now = priority == 0xffff && initialize == 0)
        taskEvent.destroy();
}

void staticInitGHydraResourceCheckEvent(int initialize, int priority) __asm__("FUN_080b3ee4");

void staticInitGHydraResourceCheckEvent(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        resourceCheckEvent.construct(nameOfResourceCheckEvent);
    if (int now = priority == 0xffff && initialize == 0)
        resourceCheckEvent.destroy();
}

void staticInitEventLayerEvent(int initialize, int priority) __asm__("FUN_080b510c");

void staticInitEventLayerEvent(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        layerEvent.construct(nameOfLayerEvent);
    if (int now = priority == 0xffff && initialize == 0)
        layerEvent.destroy();
}

void staticInitEventGHydraInterfaceNotificationEvent(int initialize, int priority) __asm__("FUN_08c8a554");

void staticInitEventGHydraInterfaceNotificationEvent(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        gHydraInterfaceNotificationEvent.construct(nameOfGHydraInterfaceNotificationEvent);
    if (int now = priority == 0xffff && initialize == 0)
        gHydraInterfaceNotificationEvent.destroy();
}

void staticInitHydraInterfaceResponseEvent(int initialize, int priority) __asm__("FUN_08c8b4b8");

void staticInitHydraInterfaceResponseEvent(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        responseEvent.construct(nameOfResponseEvent);
    if (int now = priority == 0xffff && initialize == 1)
        responseEventCreator.construct(nameOfResponseEvent, createResponseEvent);
    if (int now = priority == 0xffff && initialize == 0)
        responseEventCreator.destroy();
    if (int now = priority == 0xffff && initialize == 0)
        responseEvent.destroy();
}

void staticInitHydraInterfaceRequestEvent(int initialize, int priority) __asm__("FUN_08c8baf4");

void staticInitHydraInterfaceRequestEvent(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        requestEvent.construct(nameOfRequestEvent);
    if (int now = priority == 0xffff && initialize == 1)
        requestEventCreator.construct(nameOfRequestEvent, createRequestEvent);
    if (int now = priority == 0xffff && initialize == 0)
        requestEventCreator.destroy();
    if (int now = priority == 0xffff && initialize == 0)
        requestEvent.destroy();
}

void staticInitHydraClientVersion(int initialize, int priority) __asm__("FUN_08c8965c");

void staticInitHydraClientVersion(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        clientVersion.construct(1, 0);
    if (int now = priority == 0xffff && initialize == 0)
        clientVersion.destroy();
}

void staticInitHydraServerVersion(int initialize, int priority) __asm__("FUN_08c8a2b8");

void staticInitHydraServerVersion(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        serverVersion.construct(1, 0);
    if (int now = priority == 0xffff && initialize == 0)
        serverVersion.destroy();
}
