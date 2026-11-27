/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.event;

import de.audi.atip.hmi.event.ATIPEventListener;
import de.audi.atip.hmi.event.EventFactory;

public abstract class ATIPEvent {
    public static final int ATIP_FIRST_ID = 10001;
    private EventFactory eventFactory;
    private ATIPEventListener receiver;
    private int id;
    private long posted;
    private boolean consumed;

    public ATIPEvent(ATIPEventListener aTIPEventListener, int n) {
        this.receiver = aTIPEventListener;
        this.id = n;
    }

    public void dispatch() {
        if (this.receiver != null) {
            this.receiver.processEvent(this);
        }
        this.dispose();
    }

    public void dispose() {
        if (this.eventFactory != null) {
            this.eventFactory.dispose(this);
        }
        this.posted = 0L;
    }

    public void setEventFactory(EventFactory eventFactory) {
        this.eventFactory = eventFactory;
    }

    public ATIPEventListener getReceiver() {
        return this.receiver;
    }

    public int getID() {
        return this.id;
    }

    public long getPosted() {
        return this.posted;
    }

    public void setPostedNow() {
        this.posted = System.currentTimeMillis();
    }

    public void consume() {
        this.consumed = true;
    }

    public boolean isConsumed() {
        return this.consumed;
    }
}

