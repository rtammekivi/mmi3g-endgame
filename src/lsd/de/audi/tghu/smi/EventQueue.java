/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.smi;

import de.audi.tghu.smi.AbstractStateMachine;
import de.audi.tghu.smi.Logger;

class EventQueue {
    private static final int DEFAULT_CAPACITY = 8;
    private AbstractStateMachine stateMachine;
    private Logger logger;
    private int size = 0;
    private int[] eventBuffer;
    private int nextEventIdx = 0;
    private int lastEventIdx;

    public EventQueue(AbstractStateMachine abstractStateMachine, Logger logger) {
        this(abstractStateMachine, logger, 8);
    }

    public EventQueue(AbstractStateMachine abstractStateMachine, Logger logger, int n) {
        this.stateMachine = abstractStateMachine;
        this.logger = logger;
        this.eventBuffer = new int[n];
        this.lastEventIdx = this.eventBuffer.length - 1;
    }

    public int size() {
        return this.size;
    }

    public boolean isEmpty() {
        return this.size == 0;
    }

    public synchronized void enqueueEvent(int n) {
        if (n <= -1) {
            return;
        }
        if (this.size == this.eventBuffer.length) {
            this.logger.sm[this.stateMachine.getTerminalID()].log(1000, "event queue overflow (capacity = " + this.eventBuffer.length + ")");
            AbstractStateMachine.criticalError("event queue overflow");
            return;
        }
        this.lastEventIdx = (this.lastEventIdx + 1) % this.eventBuffer.length;
        this.eventBuffer[this.lastEventIdx] = n;
        ++this.size;
    }

    public synchronized int getNextEvent() {
        if (this.isEmpty()) {
            return -1;
        }
        int n = this.eventBuffer[this.nextEventIdx];
        this.nextEventIdx = (this.nextEventIdx + 1) % this.eventBuffer.length;
        --this.size;
        return n;
    }
}

