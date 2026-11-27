/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.data.exchange;

public class UnsupportedVersionException
extends Exception {
    private final int expectedVersion;
    private final int currentVersion;

    UnsupportedVersionException(int n, int n2) {
        super("Expected version " + n + ", but was " + n2);
        this.expectedVersion = n;
        this.currentVersion = n2;
    }

    public int getExpectedVersion() {
        return this.expectedVersion;
    }

    public int getCurrentVersion() {
        return this.currentVersion;
    }
}

