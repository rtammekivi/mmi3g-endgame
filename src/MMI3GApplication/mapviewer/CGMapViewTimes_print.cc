/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct SGMapViewTimes {
    void setPrinted(int printed)
    {
        if (printed < m_count)
            m_printed = printed;
    }

    int m_count;
    int m_times[4];
    int m_printed;
};

extern SGMapViewTimes mapViewTimes __asm__("d_09d8bb40");
extern const char mapViewTimesTitle[] __asm__("s_0983515c");

void printMapViewTimes(SGMapViewTimes *times, int all, int from, int to, const char *title) __asm__("FUN_0935be14");
int handleMapViewerTimesStatistics() __asm__("FUN_08d42f20");

int handleMapViewerTimesStatistics()
{
    mapViewTimes.setPrinted(0);
    printMapViewTimes(&mapViewTimes, 1, 0, 0, mapViewTimesTitle);
    return 0;
}
