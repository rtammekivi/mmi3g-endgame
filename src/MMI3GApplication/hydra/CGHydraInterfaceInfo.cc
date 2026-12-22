/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */

struct CHBInterfaceInfo {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    const int *m_requests;
    const int *m_responses;
};

extern int hydraInfoReady __asm__("d_09a5a064");
extern const int *hydraRequests __asm__("d_09a5a068");
extern const int *hydraResponses __asm__("d_09a5a06c");
extern CHBInterfaceInfo hydraInfo __asm__("d_09d0af28");
extern const int hydraRequestTable[] __asm__("d_0980aae8");
extern const int hydraResponseTable[] __asm__("d_0980ab8c");

CHBInterfaceInfo *hydraInterfaceInfo() __asm__("FUN_08c8989c");

CHBInterfaceInfo *hydraInterfaceInfo()
{
    if (!hydraInfoReady) {
        hydraRequests = hydraRequestTable;
        hydraResponses = hydraResponseTable;
        hydraInfo.m_0 = 14;
        hydraInfo.m_4 = 10;
        hydraInfo.m_8 = 5;
        hydraInfo.m_12 = 41;
        hydraInfo.m_requests = hydraRequestTable;
        hydraInfo.m_responses = hydraResponseTable;
        hydraInfo.m_16 = 12;
        hydraInfo.m_20 = 0;
        hydraInfoReady = 1;
    }
    return &hydraInfo;
}
