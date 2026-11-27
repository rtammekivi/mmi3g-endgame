/*
 * Decompiled with CFR 0.152.
 */
package java.security;

import java.io.PrintStream;
import java.io.PrintWriter;

public class PrivilegedActionException
extends Exception {
    private static final long serialVersionUID = 4724086851538908602L;
    private Exception exception;

    public PrivilegedActionException(Exception exception) {
        this.exception = exception;
    }

    public Exception getException() {
        return this.exception;
    }

    public synchronized void printStackTrace(PrintStream printStream) {
        printStream.print(this.getClass().getName());
        printStream.print(": ");
        this.exception.printStackTrace(printStream);
    }

    public synchronized void printStackTrace(PrintWriter printWriter) {
        printWriter.print(this.getClass().getName());
        printWriter.print(": ");
        this.exception.printStackTrace(printWriter);
    }

    public String toString() {
        return String.valueOf(super.toString()) + ": " + this.exception;
    }
}

