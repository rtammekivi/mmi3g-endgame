/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.AbstractModel;
import de.audi.atip.hmi.model.BrowserListener;
import de.audi.atip.hmi.modelaccess.BrowserModelApp;
import de.audi.atip.hmi.modelaccess.BrowserModelGUI;

public class BrowserModel
extends AbstractModel
implements BrowserModelApp,
BrowserModelGUI {
    public static final int SK_HOME = 1;
    public static final int SK_FORWARD = 2;
    public static final int SK_BACKWARD = 3;
    BrowserListener browserListener = AbstractModel.DUMMY_LISTENER;

    public BrowserModel(int n) {
        super(n, 0);
    }

    public int getModelType() {
        return 0;
    }

    public void clear() {
    }

    protected void copy(AbstractModel abstractModel) {
    }

    public void setBrowserListener(BrowserListener browserListener) {
        if (browserListener != null) {
            this.browserListener = browserListener;
        }
    }

    public void keyPressed(int n) {
        try {
            this.browserListener.keyPressed(this.getID(), n);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    public void keyReleased(int n) {
        try {
            this.browserListener.keyReleased(this.getID(), n);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    public void keyTyped(int n) {
        try {
            this.browserListener.keyTyped(this.getID(), n);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    public void decrement(int n) {
        try {
            this.browserListener.decrement(this.getID(), n);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    public void increment(int n) {
        try {
            this.browserListener.increment(this.getID(), n);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    public void moveNW(int n) {
        try {
            this.browserListener.moveNW(this.getID(), n);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    public void moveN(int n) {
        try {
            this.browserListener.moveN(this.getID(), n);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    public void moveNE(int n) {
        try {
            this.browserListener.moveNE(this.getID(), n);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    public void moveE(int n) {
        try {
            this.browserListener.moveE(this.getID(), n);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    public void moveSE(int n) {
        try {
            this.browserListener.moveSE(this.getID(), n);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    public void moveS(int n) {
        try {
            this.browserListener.moveS(this.getID(), n);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    public void moveSW(int n) {
        try {
            this.browserListener.moveSW(this.getID(), n);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    public void moveW(int n) {
        try {
            this.browserListener.moveW(this.getID(), n);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    public void moveMiddle() {
        try {
            this.browserListener.moveMiddle(this.getID());
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    public boolean isEmpty() {
        return false;
    }
}

