// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.atip.statemachine;

import java.util.ArrayList;

public final class State implements Cloneable
{
    private static final int[] EMPTY_INT_LIST;
    private static final int MAX_POOL_SIZE = 128;
    public static final int COMPOSITE_FLAG = 1;
    public static final int ENTER_ACTION_FLAG = 2;
    public static final int EXIT_ACTION_FLAG = 4;
    public static final int MEDIATOR_FLAG = 8;
    public static final int HISTORY_FLAG = 16;
    public static final int SHALLOW_HISTORY_FLAG = 48;
    public static final int DEEP_HISTORY_FLAG = 80;
    public static final int SMM_SLOT_FLAG = 129;
    public static final int INCLUDE_FLAG = 257;
    public static final int INCLUDE_SLOT_FLAG = 593;
    private static ArrayList objPool;
    private int stateID;
    private int superstateID;
    private int[] triggerEventList;
    private int[] outgoingTransitionList;
    private boolean isComposite;
    private int includeStateID;
    private int screenID;
    private int flags;
    private int[] mediatorList;
    
    private State() {
        this.stateID = -1;
        this.superstateID = -1;
        this.triggerEventList = State.EMPTY_INT_LIST;
        this.outgoingTransitionList = State.EMPTY_INT_LIST;
        this.isComposite = false;
        this.includeStateID = -1;
        this.screenID = -1;
        this.flags = 0;
        this.mediatorList = State.EMPTY_INT_LIST;
    }
    
    public static State newSimpleState(final int stateID, final int superstateID, final int flags, final int screenID, final int[] triggerEventList, final int[] outgoingTransitionList, final int[] mediatorList) {
        final State instance = newInstance();
        instance.stateID = stateID;
        instance.superstateID = superstateID;
        instance.isComposite = false;
        instance.flags = flags;
        instance.includeStateID = -1;
        instance.screenID = screenID;
        instance.triggerEventList = triggerEventList;
        instance.outgoingTransitionList = outgoingTransitionList;
        instance.mediatorList = mediatorList;
        return instance;
    }
    
    public static State newCompositeState(final int stateID, final int superstateID, final int flags, final int[] triggerEventList, final int[] outgoingTransitionList, final int[] mediatorList) {
        if ((flags & 0x30) == 0x30 && (flags & 0x50) == 0x50) {
            throw new IllegalArgumentException("A composite state may have either a shallow or deep history, not both!");
        }
        final State instance = newInstance();
        instance.stateID = stateID;
        instance.superstateID = superstateID;
        instance.isComposite = true;
        instance.flags = flags;
        instance.includeStateID = -1;
        instance.screenID = -1;
        instance.triggerEventList = triggerEventList;
        instance.outgoingTransitionList = outgoingTransitionList;
        instance.mediatorList = mediatorList;
        return instance;
    }
    
    public static State newIncludeSlot(final int stateID, final int superstateID, final int flags, final int[] triggerEventList, final int[] outgoingTransitionList, final int includeStateID) {
        if ((flags & 0x30) == 0x30 || (flags & 0x50) != 0x50) {
            throw new IllegalArgumentException("An include slot must have no shallow history, but a deep history!");
        }
        final State instance = newInstance();
        instance.stateID = stateID;
        instance.superstateID = superstateID;
        instance.isComposite = true;
        instance.flags = flags;
        instance.includeStateID = includeStateID;
        instance.screenID = -1;
        instance.triggerEventList = triggerEventList;
        instance.outgoingTransitionList = outgoingTransitionList;
        instance.mediatorList = State.EMPTY_INT_LIST;
        return instance;
    }
    
    public Object clone() {
        final State instance = newInstance();
        instance.stateID = this.stateID;
        instance.superstateID = this.superstateID;
        instance.isComposite = this.isComposite;
        instance.flags = this.flags;
        instance.includeStateID = this.includeStateID;
        instance.screenID = this.screenID;
        instance.triggerEventList = this.triggerEventList;
        instance.outgoingTransitionList = this.outgoingTransitionList;
        instance.mediatorList = this.mediatorList;
        return instance;
    }
    
    private static State newInstance() {
        State state = null;
        final int size = State.objPool.size();
        if (size > 0) {
            state = (State)State.objPool.remove(size - 1);
        }
        if (state != null) {
            return state;
        }
        return new State();
    }
    
    public int getStateID() {
        return this.stateID;
    }
    
    public int getSuperstateID() {
        return this.superstateID;
    }
    
    public int getOutgoingTransition(final int n) {
        for (int i = 0; i < this.triggerEventList.length; ++i) {
            if (n == this.triggerEventList[i]) {
                return this.outgoingTransitionList[i];
            }
        }
        return -1;
    }
    
    public boolean isComposite() {
        return this.isComposite;
    }
    
    public boolean isInclude() {
        return (this.flags & 0x101) == 0x101;
    }
    
    public boolean isIncludeSlot() {
        return (this.flags & 0x251) == 0x251;
    }
    
    public int getIncludeStateID() {
        return this.includeStateID;
    }
    
    public int getScreenID() {
        return this.screenID;
    }
    
    public boolean hasHistory() {
        return (this.flags & 0x10) == 0x10;
    }
    
    public boolean hasShallowHistory() {
        return (this.flags & 0x30) == 0x30;
    }
    
    public boolean hasDeepHistory() {
        return (this.flags & 0x50) == 0x50;
    }
    
    public boolean hasEnterAction() {
        return (this.flags & 0x2) != 0x0;
    }
    
    public boolean hasExitAction() {
        return (this.flags & 0x4) != 0x0;
    }
    
    public boolean hasEventMediators() {
        return (this.flags & 0x8) != 0x0;
    }
    
    public int[] getEventMediatorIDs() {
        return this.mediatorList;
    }
    
    public void dispose() {
        if (State.objPool.size() < 128) {
            State.objPool.add(this);
        }
    }
    
    static {
        EMPTY_INT_LIST = new int[0];
        State.objPool = new ArrayList(128);
    }
}
