struct spot_command {
    char name[32];
    void (*func)(char *args);
};

int _tbox_spot_commander_initialize(const char *name, struct spot_command *commands, int number);
