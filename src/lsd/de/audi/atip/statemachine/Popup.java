/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.statemachine;

import java.util.ArrayList;

public class Popup {
    private static ArrayList objPool = new ArrayList(8);
    private int popupID = -1;
    private int priority = 0;
    private int topLevelState = -1;

    private Popup() {
    }

    public static Popup newPopup(int n, int n2, int n3) {
        Popup popup = Popup.newInstance();
        popup.popupID = n;
        popup.priority = n2;
        popup.topLevelState = n3;
        return popup;
    }

    private static Popup newInstance() {
        Popup popup = null;
        int n = objPool.size();
        if (n > 0) {
            popup = (Popup)objPool.remove(n - 1);
        }
        if (popup != null) {
            return popup;
        }
        return new Popup();
    }

    public int getPopupID() {
        return this.popupID;
    }

    public int getPriority() {
        return this.priority;
    }

    public int getTopLevelState() {
        return this.topLevelState;
    }
}

