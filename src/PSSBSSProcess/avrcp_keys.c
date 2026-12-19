/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
enum { CONNS = 4, COMMANDS = 15 };

static struct {
    void *conn;
    void *key[COMMANDS];
} tab[CONNS];

void a2dp_dbg_conn(const char *tag, int a, int b, int c);

static int command_of_event(int ev)
{
    switch (ev) {
    case 1:
        return 0;
    case 2:
        return 1;
    case 4:
        return 4;
    case 5:
        return 3;
    }
    if (ev >= 0xa0 && ev <= 0xa9)
        return ev - 0xa0 + 5;
    return -1;
}

void avrcp_keyPut(void *conn, int command, void *key)
{
    int i;

    if (conn == 0 || command < 0 || command >= COMMANDS || command == 2)
        return;
    for (i = 0; i < CONNS && tab[i].conn != conn && tab[i].conn != 0; i++)
        ;
    if (i == CONNS) {
        a2dp_dbg_conn("avrcpkey full", command, 0, 0);
        return;
    }
    tab[i].conn = conn;
    if (tab[i].key[command] != 0)
        a2dp_dbg_conn("avrcpkey overlap", command, 0, 0);
    tab[i].key[command] = key;
}

void *avrcp_keyTake(void *conn, int ev)
{
    int command = command_of_event(ev);
    void *key = 0;
    int i;
    int k;

    if (command < 0 && ev != 49)
        return 0;
    for (i = 0; i < CONNS && tab[i].conn != conn; i++)
        ;
    if (i == CONNS)
        return 0;
    if (command >= 0) {
        key = tab[i].key[command];
        tab[i].key[command] = 0;
        if (key == 0)
            a2dp_dbg_conn("avrcpkey none", ev, 0, 0);
    }
    if (ev == 5 || ev == 49)
        for (k = 0; k < COMMANDS; k++)
            tab[i].key[k] = 0;
    return key;
}
