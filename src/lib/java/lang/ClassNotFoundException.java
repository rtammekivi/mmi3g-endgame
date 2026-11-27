/*
 * Decompiled with CFR 0.152.
 */
package java.lang;

import java.io.PrintStream;
import java.io.PrintWriter;

public class ClassNotFoundException
extends Exception {
    private static final long serialVersionUID = 9176873029745254542L;
    private Throwable ex;

    public ClassNotFoundException() {
    }

    public ClassNotFoundException(String string) {
        super(string);
    }

    public ClassNotFoundException(String string, Throwable throwable) {
        super(string);
        this.ex = throwable;
    }

    public Throwable getException() {
        return this.ex;
    }

    public synchronized void printStackTrace(PrintStream printStream) {
        if (this.ex != null) {
            if (this.getMessage() == null) {
                printStream.print(this.getClass().getName());
                printStream.print(": ");
            } else {
                printStream.println(this.toString());
                printStream.print("   ");
            }
            this.ex.printStackTrace(printStream);
        } else {
            super.printStackTrace(printStream);
        }
    }

    public synchronized void printStackTrace(PrintWriter printWriter) {
        if (this.ex != null) {
            if (this.getMessage() == null) {
                printWriter.print(this.getClass().getName());
                printWriter.print(": ");
            } else {
                printWriter.println(this.toString());
                printWriter.print("   ");
            }
            this.ex.printStackTrace(printWriter);
        } else {
            super.printStackTrace(printWriter);
        }
    }
}

