/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app.conn;

import de.audi.atip.util.IntegerList;

public class ConnectionList {
    private final IntegerList list;

    ConnectionList(int n) {
        this.list = new IntegerList(n);
    }

    boolean contains(int n) {
        return this.list.indexOf(n) != -1;
    }

    void add(int n) {
        int n2 = this.list.indexOf(n);
        if (n2 == -1) {
            this.list.add(n);
        }
    }

    void remove(int n) {
        int n2 = this.list.indexOf(n);
        if (n2 != -1) {
            this.list.remove(n2);
        }
    }

    int[] toArray() {
        return this.list.toArray();
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer();
        int[] nArray = this.list.toArray();
        if (nArray.length > 0) {
            stringBuffer.append(nArray[0]);
        }
        for (int i = 1; i < nArray.length; ++i) {
            stringBuffer.append(", ");
            stringBuffer.append(nArray[i]);
        }
        return stringBuffer.toString();
    }
}

