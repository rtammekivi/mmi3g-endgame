/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.error;

public class FatalSystemError
extends Error {
    private Throwable cause;

    public FatalSystemError() {
    }

    public FatalSystemError(String string) {
        super(string);
    }

    public FatalSystemError(Throwable throwable) {
        this.cause = throwable;
    }

    public FatalSystemError(String string, Throwable throwable) {
        super(string);
        this.cause = throwable;
    }

    public Throwable getCause() {
        return this.cause;
    }
}

