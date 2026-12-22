/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
#include "CGnTrace.h"

class CGHydraServer;

void initializeGdbServer(CGHydraServer *server) __asm__("FUN_08c8ff68");
void initializeLitServer(CGHydraServer *server) __asm__("FUN_08c9c664");
void initializeAtlasServer(CGHydraServer *server) __asm__("FUN_08c8c440");
void initializeTerrainServer(CGHydraServer *server) __asm__("FUN_08c9fdd4");
void initializeTrailServer(CGHydraServer *server) __asm__("FUN_08ca1508");
void initializeServers(CGHydraServer *server) __asm__("FUN_08c873d8");

void initializeServers(CGHydraServer *server)
{
    CGnTraceNull trace;
    initializeGdbServer(server);
    initializeLitServer(server);
    initializeAtlasServer(server);
    initializeTerrainServer(server);
    initializeTrailServer(server);
}

class CGClient;

void initializeAtlasClient(CGClient *client) __asm__("FUN_09245600");
void initializeGdbClient(CGClient *client) __asm__("FUN_09245aa0");
void initializeLitClient(CGClient *client) __asm__("FUN_09245d80");
void initializeTerrainClient(CGClient *client) __asm__("FUN_09245e98");
void initializeTrailClient(CGClient *client) __asm__("FUN_09246010");
void initializeClients(CGClient *client) __asm__("FUN_08c87418");

void initializeClients(CGClient *client)
{
    CGnTraceNull trace;
    initializeAtlasClient(client);
    initializeGdbClient(client);
    initializeLitClient(client);
    initializeTerrainClient(client);
    initializeTrailClient(client);
}
