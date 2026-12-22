#ifndef CGRMTASK_H
#define CGRMTASK_H

#pragma interface

class CRouteManager;

class CNavDatabase {
public:
    void open() __asm__("FUN_08ebbbac");
    void refresh() __asm__("FUN_08ebbc2c");
    int isAvailable() __asm__("FUN_08ebbc9c");

private:
    int m_state;
};

class CGrmTask {
public:
    void run() __asm__("FUN_08207f50");
    void initialize() __asm__("FUN_08207e60");
    void waitForDatabase(int wait) __asm__("FUN_08207768");

private:
    void openRoutes() __asm__("FUN_08207dbc");
    void processRequests() __asm__("FUN_08207ee8");

    int m_0;
    CRouteManager *m_routes;
    int m_initialized;
    int m_12[2];
    CNavDatabase m_database;
};

void waitForPowerUp() __asm__("FUN_08209940");

#endif
