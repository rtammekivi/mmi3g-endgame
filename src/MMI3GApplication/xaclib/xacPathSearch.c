/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-optimize-sibling-calls */
/* asmtree-syms: memset=0x0804b7cc */

void *memset(void *destination, int value, unsigned size);

typedef struct {
    char m_pad[20];
    int m_segment;
} SXacPathStart;

typedef struct {
    int m_0;
    int (*m_check)(int, int, int);
    char m_pad8[8];
    char m_state[28];
    char m_start[16];
    int m_length;
    short m_count;
} SXacPathSearch;

typedef struct {
    short m_0;
    unsigned short m_length : 5;
    unsigned short m_restrictions : 4;
    unsigned short m_rest : 7;
    short m_flags;
    short m_6;
} SXacWayFlags;

int xacReadPath(int graph, int segment, int kind, char *buffer) __asm__("FUN_08278740");
int xacFollowPath(int graph, SXacPathStart *start, int target, char *buffer) __asm__("FUN_08271914");
int xacFindPath(int graph, SXacPathStart *start, int target) __asm__("FUN_08271bcc");
int xacCheckPath(int, int, int) __asm__("FUN_082718c0");
int xacPathStart(int graph, SXacPathSearch *search, char *start) __asm__("FUN_08270ec8");
int xacSearchPath(int graph, SXacPathSearch *search, int target, int start) __asm__("FUN_0827134c");
int xacStartPath(int graph, SXacPathSearch *search, int target) __asm__("FUN_0827185c");
int xacIsRestricted(int isClosed, SXacWayFlags flags) __asm__("FUN_08273c08");

int xacFindPath(int graph, SXacPathStart *start, int target)
{
    char buffer[200];

    if (xacReadPath(graph, start->m_segment, 3, buffer))
        return -1;
    return xacFollowPath(graph, start, target, buffer);
}

int xacStartPath(int graph, SXacPathSearch *search, int target)
{
    memset(search->m_state, 0, sizeof(search->m_state));
    search->m_length = 0;
    search->m_count = 0;
    search->m_check = xacCheckPath;
    return xacSearchPath(graph, search, target, xacPathStart(graph, search, search->m_start));
}

int xacIsRestricted(int isClosed, SXacWayFlags flags)
{
    int result = 0;

    if (isClosed || flags.m_restrictions || flags.m_flags >> 12 & 1)
        result = 1;
    return result;
}
