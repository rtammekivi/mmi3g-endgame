/*
 * Decompiled with CFR 0.152.
 */
package java.lang.reflect;

import java.io.PrintStream;
import java.io.PrintWriter;

public class InvocationTargetException
extends Exception {
    private static final long serialVersionUID = 4085088731926701167L;
    private Throwable target;

    protected InvocationTargetException() {
    }

    public InvocationTargetException(Throwable throwable) {
        this.target = throwable;
    }

    public InvocationTargetException(Throwable throwable, String string) {
        super(string);
        this.target = throwable;
    }

    public Throwable getTargetException() {
        return this.target;
    }

    public synchronized void printStackTrace(PrintStream printStream) {
        Throwable throwable = this.getTargetException();
        if (throwable == null) {
            super.printStackTrace(printStream);
        } else {
            printStream.print(this.getClass().getName());
            printStream.print(": ");
            throwable.printStackTrace(printStream);
        }
    }

    public synchronized void printStackTrace(PrintWriter printWriter) {
        Throwable throwable = this.getTargetException();
        if (throwable == null) {
            super.printStackTrace(printWriter);
        } else {
            printWriter.print(this.getClass().getName());
            printWriter.print(": ");
            throwable.printStackTrace(printWriter);
        }
    }
}

