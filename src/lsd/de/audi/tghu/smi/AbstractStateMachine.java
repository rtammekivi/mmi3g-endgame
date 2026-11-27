// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.smi;

import de.audi.atip.error.FatalSystemError;
import de.audi.tghu.statemachine.ATIPServices;
import de.audi.atip.statemachine.EventMediator;
import de.audi.atip.statemachine.SMModule;
import de.audi.atip.statemachine.Transition;
import de.audi.atip.statemachine.State;
import de.audi.atip.hmi.KbdService;
import de.audi.atip.statemachine.SMServices;
import de.audi.tghu.smi.ErrorLog;
import de.audi.tghu.smi.EventQueue;
import de.audi.tghu.smi.Logger;
import de.audi.tghu.smi.SMI;
import de.audi.tghu.smi.StateMachineData;

abstract class AbstractStateMachine implements SMServices
{
    private static final boolean NVIDIA_GRAPHICS;
    private static final int STATESTACK_SIZE = 48;
    private static final int MAX_MEDIATOR_EVENTS = 16;
    private static final int MAX_INTERNAL_COUNT = 600;
    private static final int WARN_INTERNAL_COUNT = 400;
    private static final int MAX_MEDIATOR_EVENT_COUNT = 100;
    private static final int WARN_MEDIATOR_EVENT_COUNT = 50;
    private KbdService keyboardService;
    protected SMI smi;
    protected Logger logger;
    protected final String tag;
    protected final ErrorLog errLog;
    protected final StateMachineData data;
    private EventQueue mediatorEventQueue;
    private boolean started;
    private int activeStates;
    private State[] activeStateStack;
    private int internalEvent;
    private int internalEventCounter;
    private int[] cur_states;
    private boolean enforceMediationEvent;
    private int tmpStates;
    private State[] tmpStateStack;
    private int restoredHistories;
    private int[] restoredHistoryStack;
    private int[] restoredStateStack;
    private boolean reinitScreen;
    private boolean animateScreenChange;
    private int trgtStateIdx;
    private boolean includeBindingChanged;
    private boolean eventProcessed;
    private boolean mediatorStarted;
    
    public AbstractStateMachine(final SMI smi, final Logger logger, final String tag, final StateMachineData data) {
        this.started = false;
        this.activeStates = 0;
        this.activeStateStack = new State[48];
        this.internalEvent = -1;
        this.internalEventCounter = 0;
        this.cur_states = new int[600];
        this.enforceMediationEvent = false;
        this.tmpStates = 0;
        this.tmpStateStack = new State[48];
        this.restoredHistories = 0;
        this.restoredHistoryStack = new int[48];
        this.restoredStateStack = new int[48];
        this.reinitScreen = false;
        this.animateScreenChange = false;
        this.trgtStateIdx = -1;
        this.includeBindingChanged = false;
        this.eventProcessed = false;
        this.mediatorStarted = false;
        this.smi = smi;
        this.logger = logger;
        this.tag = tag;
        this.mediatorEventQueue = new EventQueue(this, logger, 16);
        this.data = data;
        this.errLog = new ErrorLog(this);
    }
    
    public int getTerminalID() {
        return this.data.terminalID;
    }
    
    public String getTerminalName() {
        return this.data.terminalName;
    }
    
    public String getTag() {
        return this.tag;
    }
    
    public ErrorLog getErrorLog() {
        return this.errLog;
    }
    
    public void setKeyboardService(final KbdService keyboardService) {
        this.logger.sm[this.data.terminalID].log(1000000, 2032811, this.tag, keyboardService);
        this.keyboardService = keyboardService;
    }
    
    public KbdService getKeyboardService() {
        return this.keyboardService;
    }
    
    protected abstract int getTopLevelStateID();
    
    public boolean isInitialised() {
        return this.data.isInitialised();
    }
    
    public boolean isStarted() {
        return this.started;
    }
    
    public void start() {
        if (this.started) {
            return;
        }
        if (!this.data.isInitialised()) {
            this.logger.sm[this.data.terminalID].log(1000000, 2032812);
            return;
        }
        this.started = true;
        this.logger.sm[this.data.terminalID].log(1000000, 2032813);
        final State state = this.data.getState(this.getTopLevelStateID());
        if (!state.isComposite()) {
            this.started = false;
            this.logger.sm[this.data.terminalID].log(1000, 2032814);
            criticalError("critical error during SMI init");
            return;
        }
        this.activeStateStack[0] = state;
        this.activeStates = 1;
        this.stateEntered(state, false, false);
        this.processSMEvent(1);
        this.logger.sm[this.data.terminalID].log(1000000, 2032815);
    }
    
    public void stop() {
        if (!this.started) {
            return;
        }
        this.started = false;
        this.logger.sm[this.data.terminalID].log(1000000, 2032816);
        State state;
        for (int i = this.activeStates - 1; i >= 0; --i) {
            state = this.activeStateStack[i];
            if (this.data.isSMM4IDregistered(state.getStateID())) {
                this.stateExited(state);
            }
            else {
                this.logger.sm[this.data.terminalID].log(10000000, 2032817, state.getStateID());
            }
        }
        this.clearActiveStateStack();
        this.logger.sm[this.data.terminalID].log(1000000, 2032818);
    }
    
    public int getActiveScreenState() {
        return this.activeStateStack[this.activeStates - 1].getStateID();
    }
    
    public boolean processSMEvent(int n) {
        this.errLog.startProcessingEvent(n);
        this.eventProcessed = false;
        try {
            this.logger.sm[this.data.terminalID].log(1000000, 2032819, (Object)this.tag, (long)n);
            this.start();
            if (!this.data.isInitialised() || !this.started) {
                this.logger.sm[this.data.terminalID].log(1000000, 2032820, (Object)this.tag);
                this.logger.sm[this.data.terminalID].log(1000000, 2032821, (Object)this.tag, (long)n);
                return false;
            }
            this.animateScreenChange = false;
            this.includeBindingChanged = false;
            State state = this.processEvent(n);
            if (state != null) {
                if (this.activeStateStack[this.activeStates - 1].getStateID() != state.getStateID() || this.includeBindingChanged) {
                    this.switch2State(state);
                    int n2 = 0;
                    while (!this.mediatorEventQueue.isEmpty()) {
                        int n3 = this.mediatorEventQueue.getNextEvent();
                        if (n2 >= 50) {
                            if (n2 == 50) {
                                System.out.println("Warning: more than 50 nested mediator events (e" + n3 + ")");
                            }
                            if ((n2 - 50) % 5 == 0) {
                                this.logger.sm[this.data.terminalID].log(1000, "[%1] %2 nested mediator events (last was e%3)", (Object)this.tag, (long)n2, (long)n3);
                                this.logger.sm[this.data.terminalID].log(1000, "[%1] active state stack %4", (Object)this.tag, (Object)this.getActiveStateStackString(), 100L);
                            }
                            try {
                                Thread.sleep(n2 - 50);
                            }
                            catch (InterruptedException interruptedException) {
                                Thread.interrupted();
                            }
                            if (n2 >= 100) {
                                this.logger.sm[this.data.terminalID].log(1000, "[%1] %2 nested mediator events (last was e%3)", (Object)this.tag, (long)n2, (long)n3);
                                this.logger.sm[this.data.terminalID].log(1000, "[%1] active state stack %4", (Object)this.tag, (Object)this.getActiveStateStackString(), 100L);
                                AbstractStateMachine.criticalError("Mediator Events nested to deep!");
                            }
                        }
                        ++n2;
                        this.logger.sm[this.data.terminalID].log(1000000, 2032822, (Object)this.tag, (long)n3);
                        state = this.processEvent(n3);
                        if (state != null && this.activeStateStack[this.activeStates - 1].getStateID() != state.getStateID()) {
                            this.switch2State(state);
                        }
                        this.logger.sm[this.data.terminalID].log(1000000, 2032823, (Object)this.tag, (long)n3);
                    }
                    this.activateScreen();
                } else if (this.reinitScreen) {
                    this.activateScreen();
                } else if (!this.lockingScreen()) {
                    this.lockScreen(false);
                } else {
                    this.logger.sm[this.data.terminalID].log(1000000, 2032824, (Object)this.tag);
                }
            }
            this.mediatorStarted = false;
            this.logger.sm[this.data.terminalID].log(1000000, 2032825, (Object)this.tag, (long)n);
        }
        catch (ArrayIndexOutOfBoundsException arrayIndexOutOfBoundsException) {
            this.logger.smi.log(1000, 2032826, (Throwable)arrayIndexOutOfBoundsException);
            AbstractStateMachine.criticalError("unexpected error during SMI processing", arrayIndexOutOfBoundsException);
        }
        this.errLog.finishedProcessingEvent();
        return this.eventProcessed;
    }
    
    private String getActiveStateStackString() {
        final StringBuffer sb = new StringBuffer(256);
        sb.append('[');
        for (int i = 0; i < this.activeStates; ++i) {
            sb.append(this.activeStateStack[i]);
            if (i < this.activeStates - 1) {
                sb.append('|');
            }
        }
        sb.append(']');
        return sb.toString();
    }
    
    private State processEvent(final int n) {
        this.restoredHistories = 0;
        State state = null;
        State processInternalEvents;
        for (int i = this.activeStates - 1; i >= 0; --i) {
            state = this.triggerTransition(this.activeStateStack[i], n);
            if (state == null) {
                if (this.mediatorStarted) {
                    this.eventProcessed = true;
                    break;
                }
                state = this.processInternalEvents(this.activeStateStack[i]);
            }
            else {
                processInternalEvents = this.processInternalEvents(state);
                if (processInternalEvents != null || !this.isStarted()) {
                    state.dispose();
                    state = processInternalEvents;
                }
            }
            if (state != null || !this.isStarted()) {
                this.eventProcessed = true;
                break;
            }
        }
        return state;
    }
    
    private State processInternalEvents(State state) {
        if (this.internalEvent == -1) {
            return null;
        }
        State state2 = (State)state.clone();
        State state3 = null;
        this.internalEventCounter = 0;
        while (this.internalEvent > -1) {
            boolean bl;
            this.cur_states[this.internalEventCounter] = state2 != null ? state2.getStateID() : -1;
            ++this.internalEventCounter;
            if (this.internalEventCounter >= 400) {
                if (this.internalEventCounter == 400) {
                    System.out.println("Warning: more than 400 nestet internal events");
                }
                try {
                    Thread.sleep(this.internalEventCounter - 400);
                }
                catch (InterruptedException interruptedException) {
                    Thread.interrupted();
                }
            }
            if (this.internalEventCounter >= 600) {
                for (int i = 0; i < 600; ++i) {
                    System.out.println("" + i + ": current " + this.cur_states[i]);
                }
                AbstractStateMachine.criticalError("Internal Events nested to deep!");
            }
            bl = false;
            if (this.internalEvent == 1) {
                this.logger.sm[this.data.terminalID].log(1000000, 2032827);
                state3 = this.triggerDefaultTransition(state2);
                if (state3 == null) {
                    if (this.internalEvent != 3) {
                        this.logger.sm[this.data.terminalID].log(1000, 2032828);
                        AbstractStateMachine.criticalError("critical model error during SMI processing");
                    }
                    bl = true;
                    this.logger.sm[this.data.terminalID].log(1000000, 2032829);
                    continue;
                }
                state2.dispose();
                state2 = state3;
                this.logger.sm[this.data.terminalID].log(1000000, 2032829);
                continue;
            }
            if (this.internalEvent == 2) {
                this.logger.sm[this.data.terminalID].log(1000000, 2032830);
                state3 = this.triggerCompletionTransition(state2);
                if (state3 == null) {
                    if (this.internalEvent != 3) {
                        if (state2.getStateID() != this.getTopLevelStateID()) {
                            this.logger.sm[this.data.terminalID].log(1000, 2032831);
                            AbstractStateMachine.criticalError("critical model error during SMI processing");
                        }
                        return null;
                    }
                    bl = true;
                    this.logger.sm[this.data.terminalID].log(1000000, 2032832);
                    continue;
                }
                state2.dispose();
                state2 = state3;
                this.logger.sm[this.data.terminalID].log(1000000, 2032832);
                continue;
            }
            if (this.internalEvent == 3) {
                this.logger.sm[this.data.terminalID].log(1000000, 2032833);
                state3 = this.triggerUnboundTransition(state2);
                if (state3 == null) {
                    if (bl) {
                        this.logger.sm[this.data.terminalID].log(1000, 2032834);
                        AbstractStateMachine.criticalError("critical model error during SMI processing");
                    }
                } else {
                    bl = false;
                    state2.dispose();
                    state2 = state3;
                }
                this.logger.sm[this.data.terminalID].log(1000000, 2032835);
                continue;
            }
            this.logger.smi.log(1000, 2032836, (long)this.internalEvent);
            AbstractStateMachine.criticalError("critical error during SMI processing");
        }
        if (state3 == null) {
            state2.dispose();
        }
        return state3;
    }
    
    private State triggerTransition(final State state, final int n) {
        final int outgoingTransition = state.getOutgoingTransition(n);
        if (outgoingTransition == -1) {
            return null;
        }
        this.logger.sm[this.data.terminalID].log(10000000, 2032837, outgoingTransition);
        final Transition transition = this.data.getTransition(outgoingTransition);
        if (transition.startsMediator()) {
            this.msTransitionFired(transition);
            return null;
        }
        final State determineTrgtState = this.determineTrgtState(transition);
        if (this.internalEvent > -1) {
            this.logger.sm[this.data.terminalID].log(10000000, 2032838, this.internalEvent);
        }
        if (determineTrgtState != null) {
            this.transitionFired(transition);
        }
        return determineTrgtState;
    }
    
    private State triggerDefaultTransition(final State state) {
        this.internalEvent = -1;
        final int outgoingTransition = state.getOutgoingTransition(1);
        if (outgoingTransition == -1) {
            if (state.isComposite()) {
                if (state.hasEventMediators()) {
                    this.logger.sm[this.data.terminalID].log(10000000, 2032839, state.getStateID());
                    this.enforceMediationEvent = true;
                    return (State)state.clone();
                }
                this.logger.sm[this.data.terminalID].log(1000, 2032840, state.getStateID());
                criticalError("critical model error during SMI processing");
            }
            else {
                this.logger.smi.log(1000, 2032841, state.getStateID());
                criticalError("critical error during SMI processing");
            }
        }
        this.logger.sm[this.data.terminalID].log(10000000, 2032842, outgoingTransition);
        final Transition transition = this.data.getTransition(outgoingTransition);
        final State determineTrgtState = this.determineTrgtState(transition);
        if (determineTrgtState == null) {
            this.logger.sm[this.data.terminalID].log(100000, 2032843, outgoingTransition);
        }
        else {
            this.transitionFired(transition);
        }
        return determineTrgtState;
    }
    
    private State triggerCompletionTransition(final State state) {
        this.internalEvent = -1;
        final int outgoingTransition = state.getOutgoingTransition(2);
        if (outgoingTransition == -1) {
            if (state.getStateID() == this.getTopLevelStateID()) {
                this.stop();
                return null;
            }
            if (state.isComposite()) {
                this.logger.sm[this.data.terminalID].log(1000, 2032844, state.getStateID());
                criticalError("critical model error during SMI processing");
            }
            else {
                this.logger.smi.log(1000, 2032845, state.getStateID());
                criticalError("critical error during SMI processing");
            }
        }
        this.logger.sm[this.data.terminalID].log(10000000, 2032846, outgoingTransition);
        final Transition transition = this.data.getTransition(outgoingTransition);
        final State determineTrgtState = this.determineTrgtState(transition);
        if (determineTrgtState == null) {
            this.logger.sm[this.data.terminalID].log(100000, 2032847, outgoingTransition);
        }
        else {
            this.transitionFired(transition);
        }
        return determineTrgtState;
    }
    
    private State triggerUnboundTransition(final State state) {
        this.internalEvent = -1;
        final int outgoingTransition = state.getOutgoingTransition(3);
        if (outgoingTransition == -1) {
            this.logger.sm[this.data.terminalID].log(100000, 2032848, state.getStateID());
            return null;
        }
        this.logger.sm[this.data.terminalID].log(10000000, 2032849, outgoingTransition);
        final Transition transition = this.data.getTransition(outgoingTransition);
        final State determineTrgtState = this.determineTrgtState(transition);
        if (determineTrgtState == null) {
            this.logger.sm[this.data.terminalID].log(100000, 2032850, outgoingTransition);
        }
        else {
            this.transitionFired(transition);
        }
        if (this.internalEvent == 3) {
            this.logger.sm[this.data.terminalID].log(10000, 2032851, outgoingTransition);
            this.internalEvent = -1;
        }
        return determineTrgtState;
    }
    
    private State determineTrgtState(final Transition transition) {
        final int transitionID = transition.getTransitionID();
        int i = 0;
        this.trgtStateIdx = -1;
        if (transition.hasGuard()) {
            final SMModule smm4ID = this.data.getSMM4ID(transitionID);
            int targetStates;
            for (targetStates = transition.targetStates(), i = 0; i < targetStates; ++i) {
                this.logger.sm[this.data.terminalID].log(10000000, 2032852, transitionID, i);
                int targetState;
                try {
                    if (smm4ID.checkGuard(transitionID, i)) {
                        this.logger.sm[this.data.terminalID].log(10000000, 2032853, transitionID, i);
                        targetState = transition.getTargetState(i);
                        if (targetState > -1) {
                            break;
                        }
                        if (targetState == -10) {
                            this.internalEvent = 3;
                            continue;
                        }
                        this.logger.sm[this.data.terminalID].log(1000, 2032854, targetState, transitionID, i);
                        criticalError("critical model error during SMI processing");
                    }
                    this.logger.sm[this.data.terminalID].log(10000000, 2032855, transitionID, i);
                }
                catch (final Exception ex) {
                    this.logger.sm[this.data.terminalID].log(10000, 2032856, transitionID, i, ex);
                }
            }
            if (i == transition.targetStates()) {
                if (this.internalEvent == -10) {
                    this.logger.sm[this.data.terminalID].log(10000000, 2032857, transitionID);
                }
                return null;
            }
            this.internalEvent = -1;
        }
        int targetState2 = transition.getTargetState(i);
        if (targetState2 == -10) {
            this.internalEvent = 3;
            this.logger.sm[this.data.terminalID].log(10000000, 2032857, transitionID);
            return null;
        }
        if (targetState2 <= -1) {
            this.logger.sm[this.data.terminalID].log(1000, 2032858, transitionID, i);
            criticalError("critical model error during SMI processing");
        }
        State state = null;
        if (transition.leadsToHistory(i)) {
            state = this.data.getState(targetState2);
            if (!state.hasHistory()) {
                if (!state.isComposite()) {
                    this.logger.sm[this.data.terminalID].log(10000, 2032859, targetState2);
                }
                else {
                    this.logger.sm[this.data.terminalID].log(10000, 2032860, targetState2);
                    this.internalEvent = 1;
                    this.logger.sm[this.data.terminalID].log(10000000, 2032861, transitionID);
                }
            }
            else {
                boolean hasDeepHistory;
                do {
                    SMModule smm4ID2;
                    int includeStateID;
                    hasDeepHistory = state.hasDeepHistory();
                    if (state.isIncludeSlot()) {
                        includeStateID = state.getIncludeStateID();
                        smm4ID2 = this.data.getSMM4ID(includeStateID);
                        if (includeStateID == -10) {
                            this.internalEvent = 3;
                            this.logger.sm[this.data.terminalID].log(10000000, 2032857, transitionID);
                            break;
                        }
                        this.logger.sm[this.data.terminalID].log(10000000, 2032862, includeStateID, targetState2);
                        if (smm4ID2.bindIncludeState(includeStateID, targetState2)) {
                            this.includeBindingChanged = true;
                        }
                        this.logger.sm[this.data.terminalID].log(10000000, 2032863, targetState2);
                    }
                    else {
                        this.logger.sm[this.data.terminalID].log(10000000, 2032864, targetState2);
                    }
                    smm4ID2 = this.data.getSMM4ID(targetState2);
                    final int history = smm4ID2.getHistory(targetState2);
                    if (history <= -1) {
                        this.logger.sm[this.data.terminalID].log(1000, 2032865, targetState2);
                        criticalError("critical model error during SMI processing");
                    }
                    this.restoredStateStack[this.restoredHistories] = history;
                    this.restoredHistoryStack[this.restoredHistories] = targetState2;
                    ++this.restoredHistories;
                    state.dispose();
                    state = this.data.getState(history);
                    targetState2 = history;
                    if ((state.isComposite() && !state.isIncludeSlot()) || (state.isIncludeSlot() && !hasDeepHistory)) {
                        this.internalEvent = 1;
                        this.logger.sm[this.data.terminalID].log(10000000, 2032861, transitionID);
                    }
                } while (state.isIncludeSlot() && hasDeepHistory);
            }
        }
        else if (transition.leadsToFinalState(i)) {
            this.internalEvent = 2;
            this.logger.sm[this.data.terminalID].log(10000000, 2032866, transitionID);
            state = this.data.getState(targetState2);
        }
        else {
            state = this.data.getState(targetState2);
            if (state.isIncludeSlot()) {
                final int includeStateID2 = state.getIncludeStateID();
                if (includeStateID2 == -10) {
                    this.internalEvent = 3;
                    this.logger.sm[this.data.terminalID].log(10000000, 2032857, transitionID);
                }
                else if (includeStateID2 <= -1) {
                    this.logger.sm[this.data.terminalID].log(1000, 2032867, targetState2);
                    criticalError("critical model error during SMI processing");
                }
                else {
                    final SMModule smm4ID3 = this.data.getSMM4ID(includeStateID2);
                    this.logger.sm[this.data.terminalID].log(10000000, 2032862, includeStateID2, targetState2);
                    if (smm4ID3.bindIncludeState(includeStateID2, targetState2)) {
                        this.includeBindingChanged = true;
                    }
                    this.internalEvent = 1;
                    this.logger.sm[this.data.terminalID].log(10000000, 2032861, transitionID);
                }
            }
            else if (state.isComposite()) {
                this.internalEvent = 1;
                this.logger.sm[this.data.terminalID].log(10000000, 2032861, transitionID);
            }
        }
        this.animateScreenChange |= transition.animatesScreenChange(i);
        this.reinitScreen = transition.reinitsScreen(i);
        this.trgtStateIdx = i;
        return state;
    }
    
    private void transitionFired(final Transition transition) {
        final int transitionID = transition.getTransitionID();
        this.logger.sm[this.data.terminalID].log(10000000, 2032868, transitionID, this.trgtStateIdx);
        if (transition.hasAction(this.trgtStateIdx)) {
            this.logger.sm[this.data.terminalID].log(10000000, 2032869, transitionID, this.trgtStateIdx);
            this.callTransitionAction(transitionID);
        }
    }
    
    private void msTransitionFired(final Transition transition) {
        this.trgtStateIdx = 0;
        final int transitionID = transition.getTransitionID();
        this.logger.sm[this.data.terminalID].log(10000000, 2032870, transitionID);
        if (transition.hasAction(0)) {
            this.logger.sm[this.data.terminalID].log(10000000, 2032871, transitionID);
            this.callTransitionAction(transitionID);
        }
        final int mediator = transition.getMediator();
        final EventMediator mediator2 = this.data.getMediator(mediator);
        this.logger.sm[this.data.terminalID].log(10000000, 2032872, mediator);
        mediator2.start();
        this.mediatorStarted = true;
    }
    
    private void callTransitionAction(final int n) {
        final SMModule smm4ID = this.data.getSMM4ID(n);
        this.errLog.startExecutingTransitionAction(n);
        try {
            smm4ID.execTransitionAction(this, n, this.trgtStateIdx);
        }
        catch (final Exception ex) {
            ATIPServices.createErrorLog("exception in transition action call of transition " + n + "." + this.trgtStateIdx, ex);
            this.logger.sm[this.data.terminalID].log(10000, 2032873, n, this.trgtStateIdx, ex);
        }
        this.errLog.finishedExecutingTransitionAction();
    }
    
    private void switch2State(final State state) {
        int n;
        if ((n = this.stateInActiveStack(state.getStateID())) > -1 && !this.includeBindingChanged) {
            if (state.isComposite() && state.hasEventMediators()) {
                final int[] eventMediatorIDs = state.getEventMediatorIDs();
                for (int i = 0; i < eventMediatorIDs.length; ++i) {
                    int n2 = eventMediatorIDs[i];
                    final int stateID = state.getStateID();
                    SMModule sMModule = this.data.getSMM4ID(stateID);
                    final EventMediator eventMediator = sMModule.getEventMediator(n2);
                    this.logger.sm[this.data.terminalID].log(10000000, 2032874, n2);
                    int activate = eventMediator.activate(true);
                    if (activate > -1) {
                        this.logger.event.log(1000000, 2032875, this.data.terminalID, activate);
                        this.logger.sm[this.data.terminalID].log(10000000, 2032876, n2, activate);
                        this.mediatorEventQueue.enqueueEvent(activate);
                    }
                }
            }
            return;
        }
        this.tmpStateStack[0] = state;
        this.tmpStates = 1;
        int activeStates = this.activeStates;
        if (this.includeBindingChanged) {
            State state2;
            for (int j = 0; j < this.activeStates; ++j) {
                if (this.activeStateStack[j].isInclude()) {
                    state2 = this.data.getState(this.activeStateStack[j].getStateID());
                    if (this.activeStateStack[j].getSuperstateID() != state2.getSuperstateID()) {
                        activeStates = j;
                    }
                    state2.dispose();
                }
            }
        }
        int k = state.getSuperstateID();
        int stateInActiveStack = -1;
        while (k > -1) {
            stateInActiveStack = this.stateInActiveStack(k);
            if (stateInActiveStack > -1 && stateInActiveStack < activeStates) {
                break;
            }
            final State state3 = this.data.getState(k);
            this.tmpStateStack[this.tmpStates] = state3;
            k = state3.getSuperstateID();
            ++this.tmpStates;
        }
        if (stateInActiveStack > -1) {
            State state4;
            int stateID;
            for (int l = this.activeStates - 1; l > stateInActiveStack; --l) {
                this.stateExited(this.activeStateStack[l]);
                this.activeStateStack[l].dispose();
                this.activeStateStack[l] = null;
                --this.activeStates;
            }
            int n2 = 0;
            int n3 = 0;
            boolean b = false;
            for (int n4 = this.tmpStates - 1; n4 >= 0; --n4) {
                state4 = this.tmpStateStack[n4];
                stateID = state4.getStateID();
                this.tmpStateStack[n4] = null;
                --this.tmpStates;
                this.activeStateStack[this.activeStates] = state4;
                if (n2 == n3) {
                    b = false;
                } else {
                    b = true;
                }
                if (n2 < this.restoredHistories && this.restoredHistoryStack[n2] == stateID) {
                    ++n2;
                }
                if (n3 < this.restoredHistories && this.restoredStateStack[n3] == stateID) {
                    ++n3;
                }
                this.stateEntered(this.activeStateStack[this.activeStates], b, n4 == 0 && this.enforceMediationEvent);
                ++this.activeStates;
                if (this.activeStates > 48) {
                    this.logger.sm[this.data.terminalID].log(1000, 2032877, 48L);
                    criticalError("critical model error during SMI processing");
                }
            }
            int n5 = this.activeStateStack[this.activeStates - 1].getStateID();
            State state5;
            int stateID2;
            int stateID3;
            SMModule smm4ID;
            for (int n6 = this.activeStates - 2; n6 >= 0; --n6) {
                state5 = this.activeStateStack[n6];
                if (state5.hasShallowHistory()) {
                    stateID2 = state5.getStateID();
                    stateID3 = this.activeStateStack[n6 + 1].getStateID();
                    smm4ID = this.data.getSMM4ID(stateID2);
                    this.logger.sm[this.data.terminalID].log(10000000, 2032878, stateID2, stateID3);
                    smm4ID.setHistory(stateID2, stateID3);
                }
                else if (state5.hasDeepHistory()) {
                    stateID2 = state5.getStateID();
                    smm4ID = this.data.getSMM4ID(stateID2);
                    this.logger.sm[this.data.terminalID].log(10000000, 2032879, stateID2, n5);
                    smm4ID.setHistory(stateID2, n5);
                }
                if (state5.isIncludeSlot()) {
                    n5 = state5.getStateID();
                }
            }
        }
        else {
            this.logger.sm[this.data.terminalID].log(1000, 2032880, state.getStateID(), this.activeStateStack[this.activeStates - 1].getStateID());
            criticalError("critical model error during SMI processing");
        }
    }
    
    private void activateScreen() {
        final State state = this.activeStateStack[this.activeStates - 1];
        if (state.isComposite()) {
            this.logger.smi.log(1000, 2032881);
            criticalError("critical error during SMI processing");
        }
        int n = 1;
        for (int i = 0; i < this.activeStates; ++i) {
            if (this.activeStateStack[i].isIncludeSlot()) {
                ++n;
            }
        }
        final int[] array = new int[n];
        array[0] = this.activeStateStack[this.activeStates - 1].getScreenID();
        int n2 = 1;
        for (int j = this.activeStates - 2; j > -1; --j) {
            if (this.activeStateStack[j].isIncludeSlot()) {
                array[n2] = this.activeStateStack[j].getStateID();
                ++n2;
            }
        }
        final int screenID = state.getScreenID();
        if (screenID == -1) {
            this.logger.sm[this.data.terminalID].log(1000, 2032882, state.getStateID());
            criticalError("critical model error during SMI processing");
        }
        final boolean lockingScreen = this.lockingScreen();
        this.logger.sm[this.data.terminalID].log(1000000, 2032883, this.reinitScreen ? " & reinit" : "", (this.animateScreenChange && AbstractStateMachine.NVIDIA_GRAPHICS) ? " & animate" : "", screenID);
        try {
            this.showScreen(screenID, array, this.reinitScreen, lockingScreen, this.animateScreenChange && AbstractStateMachine.NVIDIA_GRAPHICS);
        }
        catch (final Exception ex) {
            this.logger.sm[this.data.terminalID].log(1000, 2032884, screenID, ex);
            criticalError("critical HMI error during SMI processing", ex);
        }
    }
    
    protected abstract void showScreen(final int p0, final int[] p1, final boolean p2, final boolean p3, final boolean p4);
    
    private void lockScreen(final boolean b) {
        try {
            this.smi.lockCurrentScreen(this.data.terminalID, b);
        }
        catch (final Exception ex) {
            this.logger.sm[this.data.terminalID].log(1000, 2032885, b ? "locking" : "unlocking", ex);
            criticalError("critical HMI error during SMI processing", ex);
        }
    }
    
    private boolean lockingScreen() {
        for (int i = this.activeStates - 1; i >= 0; --i) {
            final State state = this.activeStateStack[i];
            if (state.hasEventMediators()) {
                final int[] eventMediatorIDs = state.getEventMediatorIDs();
                final SMModule smm4ID = this.data.getSMM4ID(state.getStateID());
                for (int j = 0; j < eventMediatorIDs.length; ++j) {
                    if (smm4ID.getEventMediator(eventMediatorIDs[j]).locksScreen()) {
                        return true;
                    }
                }
            }
        }
        return false;
    }
    
    private void stateEntered(final State state, final boolean b, final boolean b2) {
        final int stateID = state.getStateID();
        this.logger.sm[this.data.terminalID].log(10000000, 2032886, stateID);
        final SMModule smm4ID = this.data.getSMM4ID(stateID);
        if (state.hasEnterAction()) {
            this.logger.sm[this.data.terminalID].log(10000000, 2032887, stateID);
            this.errLog.startExecutingEnterAction(stateID);
            try {
                smm4ID.execEnterAction(this, stateID);
            }
            catch (final Exception ex) {
                ATIPServices.createErrorLog("exception in enter action call of state " + stateID, ex);
                this.logger.sm[this.data.terminalID].log(10000, "error in enter action call of state " + stateID, ex);
            }
            this.errLog.finishedExecutingEnterAction();
        }
        if (state.hasEventMediators()) {
            final int[] eventMediatorIDs = state.getEventMediatorIDs();
            int n;
            EventMediator eventMediator;
            int n2;
            for (int i = 0; i < eventMediatorIDs.length; ++i) {
                n = eventMediatorIDs[i];
                eventMediator = smm4ID.getEventMediator(n);
                if (b) {
                    this.logger.sm[this.data.terminalID].log(10000000, 2032888, n);
                    n2 = eventMediator.reactivate(b2);
                }
                else {
                    this.logger.sm[this.data.terminalID].log(10000000, 2032889, n);
                    n2 = eventMediator.activate(b2);
                }
                if (n2 > -1) {
                    this.logger.event.log(1000000, 2032875, this.data.terminalID, n2);
                    this.logger.sm[this.data.terminalID].log(10000000, 2032876, n, n2);
                    this.mediatorEventQueue.enqueueEvent(n2);
                }
            }
        }
    }
    
    private void stateExited(final State state) {
        final int stateID = state.getStateID();
        this.logger.sm[this.data.terminalID].log(10000000, 2032817, stateID);
        final SMModule smm4ID = this.data.getSMM4ID(stateID);
        if (state.hasEventMediators()) {
            final int[] eventMediatorIDs = state.getEventMediatorIDs();
            EventMediator eventMediator;
            for (int i = 0; i < eventMediatorIDs.length; ++i) {
                eventMediator = smm4ID.getEventMediator(eventMediatorIDs[i]);
                this.logger.sm[this.data.terminalID].log(10000000, 2032890, eventMediatorIDs[i]);
                eventMediator.deactivate();
            }
        }
        if (state.hasExitAction()) {
            this.logger.sm[this.data.terminalID].log(10000000, 2032891, stateID);
            this.errLog.startExecutingExitAction(stateID);
            try {
                smm4ID.execExitAction(this, stateID);
            }
            catch (final Exception ex) {
                ATIPServices.createErrorLog("exception in exit action call of state " + stateID, ex);
                this.logger.sm[this.data.terminalID].log(10000, "error in exit action call of state " + stateID, ex);
            }
            this.errLog.finishedExecutingExitAction();
        }
    }
    
    private void clearActiveStateStack() {
        for (int i = 0; i < this.activeStateStack.length; ++i) {
            if (this.activeStateStack[i] != null) {
                this.activeStateStack[i].dispose();
                this.activeStateStack[i] = null;
            }
        }
        this.activeStates = 0;
    }
    
    protected void reinitActiveStateStack() {
        int stateID;
        for (int i = 0; i < this.activeStates; ++i) {
            stateID = this.activeStateStack[i].getStateID();
            if (!this.data.isSMM4IDregistered(stateID)) {
                this.logger.sm[this.data.terminalID].log(1000000, 2032892, stateID);
                this.stop();
                return;
            }
            this.activeStateStack[i].dispose();
            this.activeStateStack[i] = this.data.getState(stateID);
        }
    }
    
    private int stateInActiveStack(final int n) {
        int i;
        for (i = this.activeStates - 1; i >= 0; --i) {
            if (this.activeStateStack[i].getStateID() == n) {
                return i;
            }
        }
        return i;
    }
    
    static void criticalError(final String s) {
        criticalError(s, null);
    }
    
    static void criticalError(final String s, final Exception ex) {
        ATIPServices.createErrorLog(s, ex);
        throw new FatalSystemError(s);
    }
    
    static {
        NVIDIA_GRAPHICS = System.getProperty("animation.target", "Coral").equalsIgnoreCase("NVIDIA");
    }
}
