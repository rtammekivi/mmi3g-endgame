/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.statemachine;

import de.audi.atip.statemachine.EventMediator;
import de.audi.atip.statemachine.MediatorRegistry;
import de.audi.atip.statemachine.Popup;
import de.audi.atip.statemachine.SMServices;
import de.audi.atip.statemachine.State;
import de.audi.atip.statemachine.Transition;

public interface SMModule {
    public static final String PROP_KEY_SM_ID = "smID";
    public static final String PROP_KEY_SM_NAME = "smName";
    public static final String PROP_KEY_SMM_NAME = "smmName";
    public static final String PROP_KEY_MODULE_ID = "moduleID";
    public static final int POPUP_UNDEFINED = -1;
    public static final int STATE_UNDEFINED = -1;
    public static final int EXTSTATE_UNBOUND = -10;
    public static final int TRANSITION_UNDEFINED = -1;
    public static final int SCREEN_UNDEFINED = -1;
    public static final int MEDIATOR_UNDEFINED = -1;
    public static final int EVENT_UNDEFINED = -1;
    public static final int EVENT_ENTER = 1;
    public static final int EVENT_COMPLETION = 2;
    public static final int EVENT_EXTSTATE_UNBOUND = 3;

    public int getTerminalID();

    public String getTerminalName();

    public int getModuleID();

    public String getSMMName();

    public void setMediatorRegistry(MediatorRegistry var1);

    public void registerExternalState(String var1, int var2);

    public void deregisterExternalState(String var1);

    public boolean bindIncludeState(int var1, int var2);

    public int getTopLevelState();

    public Popup getPopup(int var1);

    public int externalStates();

    public String getExternalStateLabel(int var1);

    public int getExternalStateID(int var1);

    public State getState(int var1);

    public int getHistory(int var1);

    public void setHistory(int var1, int var2);

    public void resetHistory(int var1);

    public Transition getTransition(int var1);

    public EventMediator getEventMediator(int var1);

    public void execEnterAction(SMServices var1, int var2);

    public void execExitAction(SMServices var1, int var2);

    public void execTransitionAction(SMServices var1, int var2, int var3);

    public void execEnterAction(int var1);

    public void execExitAction(int var1);

    public void execTransitionAction(int var1, int var2);

    public boolean checkGuard(int var1, int var2);
}

