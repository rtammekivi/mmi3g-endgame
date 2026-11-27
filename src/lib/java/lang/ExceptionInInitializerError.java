/*
 * Decompiled with CFR 0.152.
 */
package java.lang;

import java.io.PrintStream;
import java.io.PrintWriter;

public class ExceptionInInitializerError
extends LinkageError {
    private static final long serialVersionUID = 1521711792217232256L;
    private Throwable exception;

    public ExceptionInInitializerError() {
    }

    public ExceptionInInitializerError(String string) {
        super(string);
    }

    public ExceptionInInitializerError(Throwable throwable) {
        this.exception = throwable;
    }

    public Throwable getException() {
        return this.exception;
    }

    public synchronized void printStackTrace(PrintStream printStream) {
        if (this.exception != null) {
            printStream.print(this.getClass().getName());
            printStream.print(": ");
            this.exception.printStackTrace(printStream);
        } else {
            super.printStackTrace(printStream);
        }
    }

    public synchronized void printStackTrace(PrintWriter printWriter) {
        if (this.exception != null) {
            printWriter.print(this.getClass().getName());
            printWriter.print(": ");
            this.exception.printStackTrace(printWriter);
        } else {
            super.printStackTrace(printWriter);
        }
    }
}

