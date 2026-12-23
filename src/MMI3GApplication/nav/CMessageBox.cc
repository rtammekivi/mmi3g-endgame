/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
class CNavPipe;

int serializeMessage(void *message, int id, char *buffer, int size, int *used) __asm__("FUN_09387b64");
void writePipe(CNavPipe *pipe, const char *buffer, int size) __asm__("FUN_08e83004");

class CMessageBox {
public:
    int show(int id, CNavPipe *pipe) __asm__("FUN_08f35964");

private:
    void *m_message;
};

int CMessageBox::show(int id, CNavPipe *pipe)
{
    char buffer[512];
    int used;
    int result = serializeMessage(m_message, id, buffer, sizeof(buffer), &used);
    if (!result)
        writePipe(pipe, buffer, used);
    return result;
}
