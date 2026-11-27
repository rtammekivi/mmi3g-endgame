/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace.appender;

import de.audi.tghu.dsitrace.ITraceEvent;

public class CyclicBuffer {
    ITraceEvent[] fStore;
    int fFirst;
    int fLast;
    int fNumElems;
    int fMaxSize;

    public CyclicBuffer(int n) throws IllegalArgumentException {
        if (n < 1) {
            throw new IllegalArgumentException("The maxSize argument is not a positive integer.");
        }
        this.fMaxSize = n;
        this.fStore = new ITraceEvent[n];
        this.fFirst = 0;
        this.fLast = 0;
        this.fNumElems = 0;
    }

    public void add(ITraceEvent iTraceEvent) {
        this.fStore[this.fLast] = iTraceEvent;
        if (++this.fLast == this.fMaxSize) {
            this.fLast = 0;
        }
        if (this.fNumElems < this.fMaxSize) {
            ++this.fNumElems;
        } else if (++this.fFirst == this.fMaxSize) {
            this.fFirst = 0;
        }
    }

    public ITraceEvent get(int n) {
        if (n < 0 || n >= this.fNumElems) {
            return null;
        }
        return this.fStore[(this.fFirst + n) % this.fMaxSize];
    }

    public int getMaxSize() {
        return this.fMaxSize;
    }

    public ITraceEvent get() {
        ITraceEvent iTraceEvent = null;
        if (this.fNumElems > 0) {
            --this.fNumElems;
            iTraceEvent = this.fStore[this.fFirst];
            this.fStore[this.fFirst] = null;
            if (++this.fFirst == this.fMaxSize) {
                this.fFirst = 0;
            }
        }
        return iTraceEvent;
    }

    public int length() {
        return this.fNumElems;
    }

    public void resize(int n) {
        if (n < 0) {
            throw new IllegalArgumentException("Negative array size not allowed.");
        }
        if (n == this.fNumElems) {
            return;
        }
        ITraceEvent[] iTraceEventArray = new ITraceEvent[n];
        int n2 = n < this.fNumElems ? n : this.fNumElems;
        for (int i = 0; i < n2; ++i) {
            iTraceEventArray[i] = this.fStore[this.fFirst];
            this.fStore[this.fFirst] = null;
            if (++this.fFirst == this.fNumElems) {
                this.fFirst = 0;
            }
        }
        this.fStore = iTraceEventArray;
        this.fFirst = 0;
        this.fNumElems = n2;
        this.fMaxSize = n;
        if (n2 == n) {
            this.fLast = 0;
        }
        else {
            this.fLast = n2;
        }
    }
}

