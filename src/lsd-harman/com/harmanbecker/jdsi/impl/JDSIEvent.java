/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.jdsi.impl;

public class JDSIEvent {
    public static final int EVENTTYPE_UNKNWON = 0;
    public static final int EVENTTYPE_BUNDLESTARTUP = 1;
    public static final int EVENTTYPE_PROCESSADDEDSERVICE = 2;
    public static final int EVENTTYPE_PROCESSREMOVEDSERVICE = 3;
    public static final int EVENTTYPE_PROCESSMODIFIEDSERVICE = 4;
    public int id;
    public Object obj1;
    public Object obj2;

    public JDSIEvent(int n) {
        this.setParams(n, null, null);
    }

    public JDSIEvent(int n, Object object) {
        this.setParams(n, object, null);
    }

    public JDSIEvent(int n, Object object, Object object2) {
        this.setParams(n, object, object2);
    }

    public void setParams(int n, Object object, Object object2) {
        this.id = n;
        this.obj1 = object;
        this.obj2 = object2;
    }
}

