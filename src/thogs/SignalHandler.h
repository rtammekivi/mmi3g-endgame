#ifndef SIGNALHANDLER_H
#define SIGNALHANDLER_H

#include <signal.h>

class SignalHandler {
public:
    SignalHandler();
    ~SignalHandler();

private:
    static void caught(int signo, siginfo_t *info, void *other);
};

#endif
