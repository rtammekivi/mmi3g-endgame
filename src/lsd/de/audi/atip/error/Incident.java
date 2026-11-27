/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.error;

public class Incident {
    long timestamp = System.currentTimeMillis();
    Throwable ex;
    String reason;
    int component;
    int affected;
    int persistence;

    Incident(Throwable throwable, String string, int n, int n2, int n3) {
        this.ex = throwable;
        this.reason = string;
        this.component = n;
        this.affected = n2;
        this.persistence = n3;
    }

    public boolean needsReset() {
        return this.affected == 3 && this.persistence == 2;
    }

    public boolean needsShutdown() {
        return this.affected == 3 && this.persistence == 3;
    }
}

