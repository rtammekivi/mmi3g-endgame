/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.jdsi.impl;

import com.harmanbecker.jdsi.JDSIActivator;
import com.harmanbecker.jdsi.impl.JDSIEvent;
import com.harmanbecker.jdsi.impl.JDSIProperties;
import java.util.LinkedList;

public class JDSIDispatcher
extends Thread {
    private JDSIActivator activator = null;
    private LinkedList list;
    private boolean dispatcherActive = false;
    private int debugInfo = -1;

    public JDSIDispatcher(JDSIActivator jDSIActivator) {
        super("JDSIDispatcher");
        this.activator = jDSIActivator;
        this.list = new LinkedList();
    }

    private boolean isDebugInfo() {
        if (-1 == this.debugInfo) {
            this.debugInfo = JDSIProperties.getPropertyDbginfoDispatcher();
        }
        return 1 == this.debugInfo;
    }

    private void log(String string) {
        if (this.isDebugInfo()) {
            System.out.println(string);
        }
    }

    public synchronized void addEvent(JDSIEvent jDSIEvent) {
        this.log("--> adding event to JDSI Dispatcher ...");
        this.list.add(jDSIEvent);
        if (100 < this.list.size()) {
            System.err.println("error : JDSIDispatcher has more than 100 entries -> 1st entry will be deleted!");
            this.getEvent();
        }
        this.log("--> DSIDispatcher : " + this.list.size() + " / " + (0 != this.list.size() ? String.valueOf(((JDSIEvent)this.list.get((int)0)).id) : "-"));
    }

    public synchronized JDSIEvent getEvent() {
        this.log("--> getting event from JDSI Dispatcher ...");
        JDSIEvent jDSIEvent = null;
        if (0 < this.list.size()) {
            this.log("--> getting event from JDSI Dispatcher ... (2)");
            jDSIEvent = (JDSIEvent)this.list.get(0);
            this.list.remove(0);
        }
        return jDSIEvent;
    }

    private boolean processEvent() {
        boolean bl = false;
        if (0 < this.list.size()) {
            JDSIEvent jDSIEvent = this.getEvent();
            if (null != this.activator) {
                this.log("--> process event in DSI Dispatcher ...");
                this.activator.processEvent(jDSIEvent);
                bl = true;
            }
        }
        return bl;
    }

    public void start() {
        if (false == this.dispatcherActive) {
            log("--> starting JDSI Dispatcher ...");
            this.dispatcherActive = true;
            super.start();
        }
    }

    public void interrupt() {
        if (false != this.dispatcherActive) {
            log("--> stopping JDSI Dispatcher ...");
            this.dispatcherActive = false;
            super.interrupt();
        }
    }

    public void run() {
        log("--> running JDSI Dispatcher ...");
        int i = 10;
        while (true) {
            if (processEvent()) {
                i = 10;
            } else {
                i--;
                if (0 > i) {
                    try {
                        i = 0;
                        Thread.sleep(100L);
                    } catch (InterruptedException e) {
                    }
                }
            }
            if (false == this.dispatcherActive) {
                break;
            }
        }
    }
}

