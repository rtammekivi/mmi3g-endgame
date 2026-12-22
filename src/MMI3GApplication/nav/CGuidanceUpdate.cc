/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
struct CGuidanceEvent {
    int m_header[1045];
    int m_time;
    int m_distance;
};

class CGuidance {
public:
    void update(CGuidanceEvent *event, int way) __asm__("FUN_082264e8");
    void clear() __asm__("FUN_08224106");
    void prepare(CGuidanceEvent *event) __asm__("FUN_082263d4");
    int calculate(CGuidanceEvent *event, int way) __asm__("FUN_08226178");

private:
    int m_values[2022];
    int m_distance;
    int m_time;
};

void setResult(int way, int result) __asm__("FUN_0820db34");

void CGuidance::update(CGuidanceEvent *event, int way)
{
    m_distance = event->m_distance;
    m_time = event->m_time;
    clear();
    prepare(event);
    if (calculate(event, way))
        setResult(way, 0);
    else
        setResult(way, -1);
}

int findWays(int way, int type, int maximum, short *count, int *ways, int *segments) __asm__("FUN_08274558");
int getNextWay(int way, int type) __asm__("FUN_08223b20");
int findOtherWay(int way) __asm__("FUN_08223bdc");

int findOtherWay(int way)
{
    short count = 0;
    int segments[32];
    int ways[32];
    if (!findWays(way, 7, 32, &count, ways, segments)) {
        for (int i = 0; i < count; i++) {
            int next = getNextWay(ways[i], 8);
            if (next != ways[i])
                return next;
        }
    }
    return 0x3ffff;
}
