/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
void hbFatal(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

extern const char sourceFileStartupHandler[] __asm__("s_099371f8");
extern const char msgUnexpectedA[] __asm__("s_09937284");
extern const char msgUnexpectedB[] __asm__("s_099372a8");

class CGBTObject;

CGBTObject *startupObjectA(void *owner) __asm__("FUN_08ff9406");
CGBTObject *startupObjectB(void *owner) __asm__("FUN_08ff942e");
void startupSetA(CGBTObject *object, int mode) __asm__("FUN_08f82714");
int startupSetB(CGBTObject *object, int mode) __asm__("FUN_08f8298c");
void startupFinish(CGBTObject *object) __asm__("FUN_08c6d43a");

class CGBTStartupHandler {
public:
    void applyA(int mode) __asm__("FUN_08f82f1c");
    void applyB(int mode) __asm__("FUN_08f82fc0");

private:
    int m_0;
    void *m_owner;
};

void CGBTStartupHandler::applyA(int mode)
{
    switch (mode) {
    case 0:
        startupSetA(startupObjectA(m_owner), 0);
        break;
    case 1:
        startupSetA(startupObjectA(m_owner), 1);
        break;
    case 2:
        startupSetA(startupObjectA(m_owner), 2);
        break;
    case 3:
        startupSetA(startupObjectA(m_owner), 3);
        break;
    default:
        hbFatal(181, sourceFileStartupHandler, msgUnexpectedA);
        return;
    }
    startupFinish(startupObjectA(m_owner));
}

void CGBTStartupHandler::applyB(int mode)
{
    switch (mode) {
    case 0:
        startupSetB(startupObjectB(m_owner), 0);
        break;
    case 1:
        startupSetB(startupObjectB(m_owner), 1);
        break;
    default:
        hbFatal(198, sourceFileStartupHandler, msgUnexpectedB);
        return;
    }
    startupFinish(startupObjectB(m_owner));
}
