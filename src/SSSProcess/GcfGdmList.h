struct GdmListItem {
    struct GdmListItem *next;
    int f4;
    int f8;
    int f12;
    int key;
};

struct GdmList {
    int f0;
    int f4;
    int f8;
    int f12;
    int f16;
    int head;
};
