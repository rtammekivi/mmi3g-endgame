/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct SUpdateState {
    unsigned int m_bit0 : 1;
    unsigned int m_bit1 : 1;
    unsigned int m_bit2 : 1;
    unsigned int m_bit3 : 1;
    unsigned int m_bit4 : 1;
    unsigned int m_bit5 : 1;
    unsigned int m_bit6 : 1;
    unsigned int m_bit7 : 1;
    unsigned int m_bits8 : 5;
    unsigned int m_bit13 : 1;
    int m_length;
    int m_eta;
    int m_trafficEta;
    int m_wayCount;
    int m_newEvents;
    int m_deletedEvents;
};

struct SConsoleCommand {
    const char *m_name;
    void *m_function;
};


extern int s_infoTrace[] __asm__("d_09cb7b44");
extern int s_debugTrace[] __asm__("d_09cb7b34");
extern const SConsoleCommand s_commands[9] __asm__("d_0947b0d0");

extern const char argumentText[] __asm__("s_0947b0a8");
extern const char aclineFunktionenInstalliertS[] __asm__("s_0947b0ac");
extern const char rcciNewroutefoundCurrNewEtaLdLdCurrNew[] __asm__("s_0947b16c");
extern const char rcciNoreroutingavailableRerouteValidForceNewWayCalcNo[] __asm__("s_0947b1b0");
extern const char rcciNoreroutingavailableRerouteInvalidForceNewWayCalcYes[] __asm__("s_0947b1f0");
extern const char scsoTmcExtraFDDDDD[] __asm__("s_0947b234");

void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
void addCommand(const char *name, void *function) __asm__("FUN_08e85280");
char *appendText(char *to, const char *from) __asm__("FUN_0804a8ec");
void *newRoute(const void *info) __asm__("FUN_082bbf04");
int routeEta(void *route) __asm__("FUN_08ecd834");
int routeLength(void *route) __asm__("FUN_08ecd7fc");
int currentEta(const void *info) __asm__("FUN_082bbe30");
int currentLength(const void *info) __asm__("FUN_082bbe4c");
int updateCause(const void *info) __asm__("FUN_082bbe84");
void *rerouteResult(const void *info) __asm__("FUN_082bbe9c");
int isNewRoute(void *result) __asm__("FUN_082e6a72");
int isCalculationForced(void *result) __asm__("FUN_082e6a82");
void initDecision(void *decision) __asm__("FUN_082bba2c");
void setEtas(void *decision, int current, int next) __asm__("FUN_082bb944");
void setLengths(void *decision, int current, int next) __asm__("FUN_082bb956");
void setCause(void *decision, int cause) __asm__("FUN_082bb968");
void acceptRoute(void *decision) __asm__("FUN_082bb978");
void forceCalculation(void *decision) __asm__("FUN_082bb932");

void installCommands() __asm__("FUN_082e6944");
int newRouteFound(void *self, const void *info, void *decision) __asm__("FUN_082e6b18");
int noReroutingAvailable(void *self, const void *info, void *decision) __asm__("FUN_082e6bf4");
void traceUpdateState(const SUpdateState *state) __asm__("FUN_082e6d78");

void installCommands()
{
    char names[500];
    names[0] = 0;
    for (unsigned int i = 0; i <= 8; i++) {
        addCommand(s_commands[i].m_name, s_commands[i].m_function);
        appendText(names, argumentText);
        appendText(names, s_commands[i].m_name);
    }
    rgTrace(s_debugTrace, aclineFunktionenInstalliertS, names);
}

int newRouteFound(void *self, const void *info, void *decision)
{
    int eta = routeEta(newRoute(info));
    int length = routeLength(newRoute(info));
    rgTrace(s_infoTrace, rcciNewroutefoundCurrNewEtaLdLdCurrNew, currentEta(info), eta, currentLength(info), length);
    initDecision(decision);
    setEtas(decision, currentEta(info), eta);
    setLengths(decision, currentLength(info), length);
    setCause(decision, updateCause(info));
    acceptRoute(decision);
    return 0;
}

int noReroutingAvailable(void *self, const void *info, void *decision)
{
    if (!isNewRoute(rerouteResult(info)) && !isCalculationForced(rerouteResult(info))) {
        initDecision(decision);
        setEtas(decision, currentEta(info), currentEta(info));
        setLengths(decision, currentLength(info), currentLength(info));
        setCause(decision, updateCause(info));
        acceptRoute(decision);
        rgTrace(s_infoTrace, rcciNoreroutingavailableRerouteValidForceNewWayCalcNo);
        return 0;
    }
    forceCalculation(decision);
    rgTrace(s_infoTrace, rcciNoreroutingavailableRerouteInvalidForceNewWayCalcYes);
    return 1;
}

void traceUpdateState(const SUpdateState *state)
{
    rgTrace(s_debugTrace, scsoTmcExtraFDDDDD, state->m_bit1, state->m_bit2, state->m_bit3, state->m_bit4, state->m_bit6, state->m_bit7, state->m_bit13, state->m_length, state->m_eta, state->m_trafficEta, state->m_wayCount, state->m_newEvents, state->m_deletedEvents);
}
