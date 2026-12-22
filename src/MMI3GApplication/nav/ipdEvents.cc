/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
struct SIpdState {
    int m_isPending;
    int m_isOffroad;
    int m_isOnIpd;
    int m_isNonIpd;
    int m_isGuided;
    int m_isDeviated;
    int m_state;
};

extern const char s_guidedEntrance[] __asm__("s_0945ccc8");
extern const char s_onIpd[] __asm__("s_0945cd00");
extern const char s_nonIpd[] __asm__("s_0945cd08");
extern const char s_offroad[] __asm__("s_0945cd10");
extern const char s_deviate[] __asm__("s_0945cd18");
extern const char s_onNonIpd[] __asm__("s_0945cd20");
extern const char s_guidedEnter[] __asm__("s_0945cd2c");

int handleEvent(SIpdState *state, int *event, int next, const char *name) __asm__("FUN_0829ae34");
void clearEvent(SIpdState *state, int *event, const char *name) __asm__("FUN_0829ad8c");
void handleEvents(SIpdState *state) __asm__("FUN_0829ae90");

void handleEvents(SIpdState *state)
{
    int isHandled = 0;
    if (!state->m_isPending)
        return;
    do {
        switch (state->m_state) {
        case 0:
            isHandled = handleEvent(state, &state->m_isOnIpd, 1, s_onIpd);
            if (!isHandled)
                isHandled = handleEvent(state, &state->m_isNonIpd, 2, s_nonIpd);
            if (!isHandled)
                isHandled = handleEvent(state, &state->m_isOffroad, 5, s_offroad);
            break;
        case 1:
            isHandled = handleEvent(state, &state->m_isOffroad, 3, s_offroad);
            if (!isHandled)
                isHandled = handleEvent(state, &state->m_isNonIpd, 2, s_nonIpd);
            break;
        case 2:
            isHandled = handleEvent(state, &state->m_isOffroad, 4, s_offroad);
            if (!isHandled)
                isHandled = handleEvent(state, &state->m_isGuided, 6, s_guidedEntrance);
            if (!isHandled)
                isHandled = handleEvent(state, &state->m_isOnIpd, 1, s_onIpd);
            break;
        case 3:
            isHandled = handleEvent(state, &state->m_isOnIpd, 1, s_onIpd);
            if (!isHandled)
                isHandled = handleEvent(state, &state->m_isNonIpd, 2, s_nonIpd);
            break;
        case 4:
            isHandled = handleEvent(state, &state->m_isNonIpd, 2, s_nonIpd);
            if (!isHandled)
                isHandled = handleEvent(state, &state->m_isOnIpd, 1, s_onIpd);
            break;
        case 5:
            isHandled = handleEvent(state, &state->m_isNonIpd, 2, s_nonIpd);
            if (!isHandled)
                isHandled = handleEvent(state, &state->m_isOnIpd, 1, s_onIpd);
            break;
        case 6:
            isHandled = handleEvent(state, &state->m_isOnIpd, 1, s_onIpd);
            if (!isHandled)
                isHandled = handleEvent(state, &state->m_isOffroad, 4, s_offroad);
            if (!isHandled)
                isHandled = handleEvent(state, &state->m_isDeviated, 2, s_deviate);
            break;
        }
    } while (isHandled);
    clearEvent(state, &state->m_isOffroad, s_offroad);
    clearEvent(state, &state->m_isOnIpd, s_onIpd);
    clearEvent(state, &state->m_isNonIpd, s_onNonIpd);
    clearEvent(state, &state->m_isGuided, s_guidedEnter);
    clearEvent(state, &state->m_isDeviated, s_deviate);
    state->m_isPending = 0;
}
