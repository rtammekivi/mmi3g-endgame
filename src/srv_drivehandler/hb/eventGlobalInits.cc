/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms:  */
void internalEventInit(int initialize, int priority) __asm__("FUN_0804e224");
void internalEventInitConstruct() __asm__("FUN_0804e288");

void internalEventInitConstruct()
{
    internalEventInit(1, 0xffff);
}

void eventContextsInit(int initialize, int priority) __asm__("FUN_0804e5f8");
void eventContextsInitConstruct() __asm__("FUN_0804e654");
void eventContextsInitDestroy() __asm__("FUN_0804e670");

void eventContextsInitConstruct()
{
    eventContextsInit(1, 0xffff);
}

void eventContextsInitDestroy()
{
    eventContextsInit(0, 0xffff);
}

void ipcEventInit(int initialize, int priority) __asm__("FUN_0804e7fc");
void ipcEventInitConstruct() __asm__("FUN_0804e860");

void ipcEventInitConstruct()
{
    ipcEventInit(1, 0xffff);
}

void traceCommandInit(int initialize, int priority) __asm__("FUN_08052d84");
void traceCommandInitDestroy() __asm__("FUN_08052e08");

void traceCommandInitDestroy()
{
    traceCommandInit(0, 0xffff);
}

void traceScopeManagerInit(int initialize, int priority) __asm__("FUN_0805e074");
void traceScopeManagerInitDestroy() __asm__("FUN_0805e148");

void traceScopeManagerInitDestroy()
{
    traceScopeManagerInit(0, 0xffff);
}

void driveInfoEventInit(int initialize, int priority) __asm__("FUN_08064dd0");
void driveInfoEventInitConstruct() __asm__("FUN_08064e34");
void driveInfoEventInitDestroy() __asm__("FUN_08064e50");

void driveInfoEventInitConstruct()
{
    driveInfoEventInit(1, 0xffff);
}

void driveInfoEventInitDestroy()
{
    driveInfoEventInit(0, 0xffff);
}

void discStatusInfoEventInit(int initialize, int priority) __asm__("FUN_08065164");
void discStatusInfoEventInitDestroy() __asm__("FUN_080651e4");

void discStatusInfoEventInitDestroy()
{
    discStatusInfoEventInit(0, 0xffff);
}

void driveHandlerTraceInit(int initialize, int priority) __asm__("FUN_080681ac");
void driveHandlerTraceInitConstruct() __asm__("FUN_080682e8");

void driveHandlerTraceInitConstruct()
{
    driveHandlerTraceInit(1, 0xffff);
}

void proxyTraceInit(int initialize, int priority) __asm__("FUN_08072de4");
void proxyTraceInitConstruct() __asm__("FUN_08072e70");

void proxyTraceInitConstruct()
{
    proxyTraceInit(1, 0xffff);
}

void rootServiceTraceInit(int initialize, int priority) __asm__("FUN_0806e534");
void rootServiceTraceInitConstruct() __asm__("FUN_0806e644");
void rootServiceTraceInitDestroy() __asm__("FUN_0806e660");

void rootServiceTraceInitConstruct()
{
    rootServiceTraceInit(1, 0xffff);
}

void rootServiceTraceInitDestroy()
{
    rootServiceTraceInit(0, 0xffff);
}

