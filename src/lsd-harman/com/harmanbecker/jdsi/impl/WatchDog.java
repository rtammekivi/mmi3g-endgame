/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.jdsi.impl;

import com.harmanbecker.jdsi.JDSIActivator;
import java.io.StringWriter;

public class WatchDog
extends Thread {
    private final long DELAY;
    JDSIActivator parent;

    public WatchDog(JDSIActivator jDSIActivator) {
        super("WatchDog");
        this.DELAY = 1000L;
        this.parent = jDSIActivator;
    }

    public void run() {
        while (true) {
            try {
                Thread.sleep(1000L);
            }
            catch (InterruptedException interruptedException) {
                break;
            }
            catch (ThreadDeath threadDeath) {
                break;
            }
            this.showInfo();
        }
    }

    private void showInfo() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("JDSI WatchDog Info : \n");
        stringWriter.write(" JDSI Manager : ");
        stringWriter.write(this.parent.getManager().getInfo());
        System.out.println(stringWriter.toString());
    }
}

