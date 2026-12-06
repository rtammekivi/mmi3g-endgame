/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct Delegate {
    int m_0;
    char *m_obj;
    unsigned m_fn;
    int m_delta;
    void callInt084838a8(int a, int b, int c) __asm__("FUN_084838a8");
    void callInt08488e88(int a, int b, int c) __asm__("FUN_08488e88");
    void callInt0849dae4(int a, int b, int c) __asm__("FUN_0849dae4");
    void callInt0849f61c(int a, int b, int c) __asm__("FUN_0849f61c");
    void callInt084a07a4(int a, int b, int c) __asm__("FUN_084a07a4");
    void callInt084a536c(int a, int b, int c) __asm__("FUN_084a536c");
    void callInt084a6dc8(int a, int b, int c) __asm__("FUN_084a6dc8");
    void callInt084b85d8(int a, int b, int c) __asm__("FUN_084b85d8");
    void callInt084bca7c(int a, int b, int c) __asm__("FUN_084bca7c");
    void callInt084c0fd4(int a, int b, int c) __asm__("FUN_084c0fd4");
    void callVoid0848391c(int a, int b) __asm__("FUN_0848391c");
    void callVoid0849db58(int a, int b) __asm__("FUN_0849db58");
    void callVoid084a0818(int a, int b) __asm__("FUN_084a0818");
    void callVoid084a53e0(int a, int b) __asm__("FUN_084a53e0");
    void callVoid084b864c(int a, int b) __asm__("FUN_084b864c");
    void callVoid084c1048(int a, int b) __asm__("FUN_084c1048");
};

typedef int (*FnInt)(void *, int, int, int);
typedef void (*FnVoid)(void *, int, int);

void Delegate::callInt084838a8(int a, int b, int c)
{
    if (m_obj && m_fn) {
        FnInt fn = (m_fn & 1) ? *(FnInt *)(*(char **)(m_obj + m_delta) + m_fn - 1) : (FnInt)m_fn;
        fn(m_obj + m_delta, a, b, c);
    }
}

void Delegate::callInt08488e88(int a, int b, int c)
{
    if (m_obj && m_fn) {
        FnInt fn = (m_fn & 1) ? *(FnInt *)(*(char **)(m_obj + m_delta) + m_fn - 1) : (FnInt)m_fn;
        fn(m_obj + m_delta, a, b, c);
    }
}

void Delegate::callInt0849dae4(int a, int b, int c)
{
    if (m_obj && m_fn) {
        FnInt fn = (m_fn & 1) ? *(FnInt *)(*(char **)(m_obj + m_delta) + m_fn - 1) : (FnInt)m_fn;
        fn(m_obj + m_delta, a, b, c);
    }
}

void Delegate::callInt0849f61c(int a, int b, int c)
{
    if (m_obj && m_fn) {
        FnInt fn = (m_fn & 1) ? *(FnInt *)(*(char **)(m_obj + m_delta) + m_fn - 1) : (FnInt)m_fn;
        fn(m_obj + m_delta, a, b, c);
    }
}

void Delegate::callInt084a07a4(int a, int b, int c)
{
    if (m_obj && m_fn) {
        FnInt fn = (m_fn & 1) ? *(FnInt *)(*(char **)(m_obj + m_delta) + m_fn - 1) : (FnInt)m_fn;
        fn(m_obj + m_delta, a, b, c);
    }
}

void Delegate::callInt084a536c(int a, int b, int c)
{
    if (m_obj && m_fn) {
        FnInt fn = (m_fn & 1) ? *(FnInt *)(*(char **)(m_obj + m_delta) + m_fn - 1) : (FnInt)m_fn;
        fn(m_obj + m_delta, a, b, c);
    }
}

void Delegate::callInt084a6dc8(int a, int b, int c)
{
    if (m_obj && m_fn) {
        FnInt fn = (m_fn & 1) ? *(FnInt *)(*(char **)(m_obj + m_delta) + m_fn - 1) : (FnInt)m_fn;
        fn(m_obj + m_delta, a, b, c);
    }
}

void Delegate::callInt084b85d8(int a, int b, int c)
{
    if (m_obj && m_fn) {
        FnInt fn = (m_fn & 1) ? *(FnInt *)(*(char **)(m_obj + m_delta) + m_fn - 1) : (FnInt)m_fn;
        fn(m_obj + m_delta, a, b, c);
    }
}

void Delegate::callInt084bca7c(int a, int b, int c)
{
    if (m_obj && m_fn) {
        FnInt fn = (m_fn & 1) ? *(FnInt *)(*(char **)(m_obj + m_delta) + m_fn - 1) : (FnInt)m_fn;
        fn(m_obj + m_delta, a, b, c);
    }
}

void Delegate::callInt084c0fd4(int a, int b, int c)
{
    if (m_obj && m_fn) {
        FnInt fn = (m_fn & 1) ? *(FnInt *)(*(char **)(m_obj + m_delta) + m_fn - 1) : (FnInt)m_fn;
        fn(m_obj + m_delta, a, b, c);
    }
}

void Delegate::callVoid0848391c(int a, int b)
{
    if (m_obj && m_fn) {
        FnVoid fn = (m_fn & 1) ? *(FnVoid *)(*(char **)(m_obj + m_delta) + m_fn - 1) : (FnVoid)m_fn;
        fn(m_obj + m_delta, a, b);
    }
}

void Delegate::callVoid0849db58(int a, int b)
{
    if (m_obj && m_fn) {
        FnVoid fn = (m_fn & 1) ? *(FnVoid *)(*(char **)(m_obj + m_delta) + m_fn - 1) : (FnVoid)m_fn;
        fn(m_obj + m_delta, a, b);
    }
}

void Delegate::callVoid084a0818(int a, int b)
{
    if (m_obj && m_fn) {
        FnVoid fn = (m_fn & 1) ? *(FnVoid *)(*(char **)(m_obj + m_delta) + m_fn - 1) : (FnVoid)m_fn;
        fn(m_obj + m_delta, a, b);
    }
}

void Delegate::callVoid084a53e0(int a, int b)
{
    if (m_obj && m_fn) {
        FnVoid fn = (m_fn & 1) ? *(FnVoid *)(*(char **)(m_obj + m_delta) + m_fn - 1) : (FnVoid)m_fn;
        fn(m_obj + m_delta, a, b);
    }
}

void Delegate::callVoid084b864c(int a, int b)
{
    if (m_obj && m_fn) {
        FnVoid fn = (m_fn & 1) ? *(FnVoid *)(*(char **)(m_obj + m_delta) + m_fn - 1) : (FnVoid)m_fn;
        fn(m_obj + m_delta, a, b);
    }
}

void Delegate::callVoid084c1048(int a, int b)
{
    if (m_obj && m_fn) {
        FnVoid fn = (m_fn & 1) ? *(FnVoid *)(*(char **)(m_obj + m_delta) + m_fn - 1) : (FnVoid)m_fn;
        fn(m_obj + m_delta, a, b);
    }
}
