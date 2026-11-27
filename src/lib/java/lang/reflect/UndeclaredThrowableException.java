/*
 * Decompiled with CFR 0.152.
 */
package java.lang.reflect;

import java.io.PrintStream;
import java.io.PrintWriter;

public class UndeclaredThrowableException
extends RuntimeException {
    private static final long serialVersionUID = 330127114055056639L;
    private Throwable undeclaredThrowable;

    public UndeclaredThrowableException(Throwable throwable) {
        this.undeclaredThrowable = throwable;
    }

    public UndeclaredThrowableException(Throwable throwable, String string) {
        super(string);
        this.undeclaredThrowable = throwable;
    }

    public Throwable getUndeclaredThrowable() {
        return this.undeclaredThrowable;
    }

    public synchronized void printStackTrace(PrintStream printStream) {
        Throwable throwable = this.getUndeclaredThrowable();
        if (throwable == null) {
            super.printStackTrace(printStream);
        } else {
            printStream.print(this.getClass().getName());
            printStream.print(": ");
            throwable.printStackTrace(printStream);
        }
    }

    public synchronized void printStackTrace(PrintWriter printWriter) {
        Throwable throwable = this.getUndeclaredThrowable();
        if (throwable == null) {
            super.printStackTrace(printWriter);
        } else {
            printWriter.print(this.getClass().getName());
            printWriter.print(": ");
            throwable.printStackTrace(printWriter);
        }
    }
}

