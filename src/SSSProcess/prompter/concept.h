struct ConceptWord {
    unsigned short *text;
    int len;
};

struct ConceptParam {
    union {
        int number;
        unsigned short *text;
        struct ConceptWord **words;
    } data;
    int count;
    unsigned int type;
};
