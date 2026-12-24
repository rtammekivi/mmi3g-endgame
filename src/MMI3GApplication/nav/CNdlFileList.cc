/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
class CNodeAllocator;

extern CNodeAllocator nodeAllocator __asm__("d_09bdeb44");

struct CNdlFileKey {
    int m_values[5];
};

class CNdlJobQueue {
public:
    int load(const CNdlFileKey *key, int position, int time, CNodeAllocator *allocator, unsigned short type,
             long long size) __asm__("FUN_08237458");
};

CNdlJobQueue *getJobQueue() __asm__("FUN_08235f4c");

struct CNdlRequest {
    int m_value;
    unsigned short m_type;
    int m_values[52];
    unsigned long long m_position;
    int m_time;
};

class CNdlFileList {
public:
    void load(const CNdlRequest *request) __asm__("FUN_08237090");

private:
    int m_value;
    CNdlFileKey m_files[40];
    unsigned long long m_starts[41];
    int m_count;
};

void CNdlFileList::load(const CNdlRequest *const request)
{
    int i;
    for (i = 1; i < m_count; i++) {
        if (request->m_position < m_starts[i])
            break;
    }
    getJobQueue()->load(&m_files[i - 1], request->m_position - m_starts[i - 1], request->m_time, &nodeAllocator,
                        request->m_type, request->m_position);
}
