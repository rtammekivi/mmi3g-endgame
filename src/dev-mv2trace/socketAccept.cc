/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _Znwj=0x0804584c _ZN9C0804c7bcC1EP9S0804c5eci=0x0804c7bc _ZN9L0804c5d06appendERKi=0x0804c5d0 */

void *operator new(unsigned int n) throw();
int listen0804c5ec(int s, int backlog) __asm__("FUN_0804cbec");
int waitRead0804c5ec(int s, int ms) __asm__("FUN_0804cc08");
int accept0804c5ec(int s) __asm__("FUN_0804cd70");

struct S0804c5ec;

struct C0804c7bc {
    int m[3];
    C0804c7bc(S0804c5ec *server, int fd);
};

struct L0804c5d0 {
    int m[4];
    void append(const int &c);
};

struct H0804c5ec {
    int m0;
    int fd;
};

struct S0804c5ec {
    int m0;
    int m4;
    L0804c5d0 m8;
    int m24;
    H0804c5ec *m28;
    C0804c7bc *accept(int ms) __asm__("FUN_0804c5ec");
};

C0804c7bc *S0804c5ec::accept(int ms)
{
    C0804c7bc *c = 0;
    if (m28) {
        if (ms < 0) {
            if (listen0804c5ec(m28->fd, 1)) {
                if (waitRead0804c5ec(m28->fd, 0) > 0) {
                    int fd = accept0804c5ec(m28->fd);
                    if (fd != -1) {
                        c = new C0804c7bc(this, fd);
                        m8.append((int)c);
                    }
                }
            }
        } else if (ms > 0) {
            if (listen0804c5ec(m28->fd, 1)) {
                if (waitRead0804c5ec(m28->fd, ms) > 0) {
                    int fd = accept0804c5ec(m28->fd);
                    if (fd != -1) {
                        c = new C0804c7bc(this, fd);
                        m8.append((int)c);
                    }
                }
            }
        } else {
            if (listen0804c5ec(m28->fd, 1)) {
                int fd = accept0804c5ec(m28->fd);
                if (fd != -1) {
                    c = new C0804c7bc(this, fd);
                    m8.append((int)c);
                }
            }
        }
    }
    return c;
}
