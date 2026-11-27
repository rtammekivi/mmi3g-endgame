/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.fwhmi;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.event.ATIPEvent;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.model.AbstractModel;
import de.audi.tghu.fwhmi.EventQueue;
import java.util.LinkedList;
import java.util.ListIterator;

public class TghuEventQueue2
extends EventQueue {
    private static final boolean DEBUG = false;
    private static final int N_HK_MAX = 4;
    private static final int T_HK_MAX = 2000;
    private LinkedList hkList = new LinkedList();
    private static final int T_EVENT_MAX = 1000;
    private final long maxEventTime = 60000L;
    private final int maxEventQueueSize = 3000;
    private int dumpedQueueSizeThreshold = 0;

    private TghuEventQueue2() {
    }

    public static EventQueue getInstance2() {
        if (EventQueue.instance == null) {
            EventQueue.instance = new TghuEventQueue2();
        }
        return EventQueue.instance;
    }

    protected void dispatchEvent(ATIPEvent aTIPEvent) {
        this.logChannelEventQueue.log(1000000, 2032499, (Object)aTIPEvent);
        this.startTime = System.currentTimeMillis();
        this.endTime = 0L;
        this.lastEvent = aTIPEvent;
        super.dispatchEvent(aTIPEvent);
        this.endTime = System.currentTimeMillis();
        ++this.nrEvents;
        this.timeProcessing += this.endTime - this.startTime;
        if (System.currentTimeMillis() - this.lastSample > 1000L) {
            this.sample();
        }
        if (AbstractModel.statistics != null && aTIPEvent instanceof ModelUpdateEvent) {
            AbstractModel.statistics.countUpdateEvent(((ModelUpdateEvent)aTIPEvent).getModelId(), this.endTime - this.startTime);
        }
        this.logChannelEventQueue.log(1000000, 2032500, (Object)aTIPEvent, this.endTime - this.startTime);
    }

    public void sample() {
        long l = System.currentTimeMillis();
        long l2 = l - this.lastSample;
        this.currentEventRate = (this.nrEvents - this.lastNrEvents) * 1000L / l2;
        this.currentEventLoad = (this.timeProcessing - this.lastTimeProcessing) * 100L / l2;
        this.logChannelEventQueue.log(10000000, 2032501, (long)this.queue.size(), this.currentEventRate, this.currentEventLoad);
        this.lastSample = l;
        this.lastNrEvents = this.nrEvents;
        this.lastTimeProcessing = this.timeProcessing;
    }

    private void checkEventHang() {
        if (this.endTime == 0L && System.currentTimeMillis() - this.startTime > 60000L) {
            this.logChannelEventQueue.log(10000, 2032502, (Object)this.lastEvent);
            this.logChannelEventQueue.log(10000, 2032503, (long)this.queue.size());
            if (this.lastLoggedEvent != this.lastEvent) {
                Framework.getErrorManager().handleError(null, "ERR: event dispatch thread hanging, event = " + this.lastEvent + ", queue size = " + this.queue.size(), 0, 3, 2);
                this.lastLoggedEvent = this.lastEvent;
            }
        }
    }

    private void checkQueueSize() {
        if (this.dumpedQueueSizeThreshold < 1500) {
            if (this.queue.size() >= 3000) {
                this.dumpedQueueSizeThreshold = this.queue.size();
                this.logChannelEventQueue.log(10000, 2032503, (long)this.queue.size());
                Framework.getErrorManager().handleError(null, "ERR: event queue size = " + this.queue.size(), 0, 0, 0);
            }
        } else {
            this.dumpedQueueSizeThreshold = this.queue.size();
        }
    }

    public synchronized void blockHardkeys() {
        this.blockingHardKeys = true;
        ListIterator listIterator = this.queue.listIterator();
        while (listIterator.hasNext()) {
            ATIPEvent aTIPEvent = (ATIPEvent)listIterator.next();
            if (!(!(aTIPEvent instanceof KeyEvent) || !this.isHardkey((KeyEvent)aTIPEvent))) {
                listIterator.remove();
            }
        }
    }

    public synchronized void unBlockHardkeys() {
        this.blockingHardKeys = false;
    }

    public synchronized void blockScreenChangeDisturbingKeys() {
        this.blockingScreenChangeDisturbingKeys = true;
        ListIterator listIterator = this.queue.listIterator();
        while (listIterator.hasNext()) {
            ATIPEvent aTIPEvent = (ATIPEvent)listIterator.next();
            if (!(!(aTIPEvent instanceof KeyEvent) || !this.isScreenChangeDisturbingKeys((KeyEvent)aTIPEvent))) {
                listIterator.remove();
            }
        }
    }

    public synchronized void unBlockScreenChangeDisturbingKeys() {
        this.blockingScreenChangeDisturbingKeys = false;
    }

    public synchronized void postEvent(ATIPEvent aTIPEvent) {
        this.checkEventHang();
        this.checkQueueSize();
        if (this.blockingScreenChangeDisturbingKeys && aTIPEvent instanceof KeyEvent && this.isScreenChangeDisturbingKeys((KeyEvent)aTIPEvent)) {
            this.logChannelEventQueue.log(10000000, 2032504, (Object)aTIPEvent);
            return;
        }
        if (this.blockingHardKeys && aTIPEvent instanceof KeyEvent && this.isHardkey((KeyEvent)aTIPEvent)) {
            this.logChannelEventQueue.log(10000000, 2032505, (Object)aTIPEvent);
            return;
        }
        if (aTIPEvent instanceof KeyEvent && this.isHardkey((KeyEvent)aTIPEvent)) {
            this.hkList.add(aTIPEvent);
            if (this.hkList.size() >= 4 && ((KeyEvent)this.hkList.getLast()).getWhen() - ((KeyEvent)this.hkList.getFirst()).getWhen() <= 2000L) {
                this.hkList.removeLast();
                ListIterator listIterator = this.hkList.listIterator();
                while (listIterator.hasNext()) {
                    ((KeyEvent)listIterator.next()).consume();
                }
                this.hkList.clear();
            }
        } else {
            this.hkList.clear();
        }
        super.postEvent(aTIPEvent);
    }

    public synchronized ATIPEvent getNextEvent() {
        ATIPEvent nextEvent;
        do {
            nextEvent = super.getNextEvent();
        } while (nextEvent instanceof KeyEvent && ((KeyEvent)nextEvent).isConsumed());
        if (nextEvent instanceof KeyEvent && this.isHardkey((KeyEvent)nextEvent) && !this.hkList.isEmpty() && nextEvent.equals(this.hkList.getFirst())) {
            this.hkList.removeFirst();
        }
        return nextEvent;
    }

    boolean isHardkey(KeyEvent keyEvent) {
        switch (keyEvent.getKeyCode()) {
            case 1: {
                return true;
            }
            case 2: {
                return true;
            }
            case 3: {
                return true;
            }
            case 4: {
                return true;
            }
            case 5: {
                return true;
            }
            case 6: {
                return true;
            }
            case 7: {
                return true;
            }
            case 8: {
                return true;
            }
        }
        return false;
    }

    boolean isScreenChangeDisturbingKeys(KeyEvent keyEvent) {
        switch (keyEvent.getKeyCode()) {
            case 11: {
                return true;
            }
            case 9: {
                return true;
            }
            case 10: {
                return true;
            }
            case 12: {
                return true;
            }
            case 17: {
                return true;
            }
            case 15: {
                return true;
            }
        }
        return false;
    }

    public String toString() {
        return "TghuEventQueue: " + super.toString();
    }
}

