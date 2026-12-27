#ifndef PCIPIC_H
#define PCIPIC_H

#define PCIPIC_CTL 0x8001be00u
#define PCIPIC_STATE 0x8001be80u
#define PCIPIC_MAGIC 0x31434950u
#define PCIPIC_BUFFERS 3
#define PCIPIC_WIDTH 800
#define PCIPIC_HEIGHT 480
#define PCIPIC_BYTES (PCIPIC_WIDTH * PCIPIC_HEIGHT * 2)
#define PCIPIC_LEASE_MS 200

struct pcipic_ctl {
    unsigned magic;
    unsigned beat;
    unsigned buffer[PCIPIC_BUFFERS];
    unsigned status;
};

struct pcipic_status {
    unsigned seq;
    unsigned index;
    unsigned decoded_ms;
    unsigned started_ms;
    unsigned skipped;
    unsigned serial;
    unsigned pad[2];
};

struct pcipic_state {
    unsigned magic;
    unsigned pictures;
    unsigned sent;
    unsigned skipped;
    unsigned dropped;
    unsigned failed;
    unsigned running;
    unsigned longest_ms;
};

#endif
