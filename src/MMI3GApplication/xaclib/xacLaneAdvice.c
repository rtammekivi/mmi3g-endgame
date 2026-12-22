/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

typedef int (*FXacLaneCheck)(const void *lane);

typedef struct {
    int m_0;
    int m_length;
    int m_segment;
    int m_lanes[1];
} SXacLaneInfo;

int xacLaneCount(const void *lanes) __asm__("FUN_08286a0c");
int xacIsLaneForced(SXacLaneInfo *info) __asm__("FUN_08286cf0");
int xacCountLanes(SXacLaneInfo *info, FXacLaneCheck check) __asm__("FUN_08286bdc");
int xacIsLaneBlocked(const void *lane) __asm__("FUN_08287034");
int xacIsLaneAdvised(const void *lane) __asm__("FUN_08287048");
int xacIsLaneOpen(const void *lane) __asm__("FUN_08287078");
extern char g_laneTrace[] __asm__("d_09cb7b44");
void xacTraceTo(char *trace, const char *format, ...) __asm__("FUN_08e832b0");
extern const char s_sameLanes[] __asm__("s_0945b81c");
int xacIsLaneAdviceUseful(SXacLaneInfo *info) __asm__("FUN_08286d08");

int xacIsLaneAdviceUseful(SXacLaneInfo *info)
{
    if (!xacIsLaneForced(info)) {
        int blocked = xacCountLanes(info, xacIsLaneBlocked);
        int advised = xacCountLanes(info, xacIsLaneAdvised);
        int others = xacLaneCount(info->m_lanes) - (blocked + advised);
        int open = xacCountLanes(info, xacIsLaneOpen);
        if (blocked == open || others == open || advised == open) {
            xacTraceTo(g_laneTrace, s_sameLanes, open);
            return 0;
        }
    }
    return 1;
}
