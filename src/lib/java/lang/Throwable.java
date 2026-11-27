/*
 * Decompiled with CFR 0.152.
 */
package java.lang;

import java.io.PrintStream;
import java.io.PrintWriter;
import java.io.Serializable;

public class Throwable
implements Serializable {
    private static final long serialVersionUID = -3042686055658047285L;
    private String detailMessage;
    private transient Object walkback;

    public Throwable() {
        this.fillInStackTrace();
    }

    public Throwable(String string) {
        this();
        this.detailMessage = string;
    }

    public native Throwable fillInStackTrace();

    public String getMessage() {
        return this.detailMessage;
    }

    public String getLocalizedMessage() {
        return this.getMessage();
    }

    private native StackTraceElement[] getStackTraceImpl();

    public void printStackTrace() {
        this.printStackTrace(System.err);
    }

    public void printStackTrace(PrintStream printStream) {
        printStream.println(this.toString());
        StackTraceElement[] stackTraceElementArray = this.getStackTraceImpl();
        int n = 0;
        while (n < stackTraceElementArray.length) {
            printStream.println("\tat " + stackTraceElementArray[n]);
            ++n;
        }
    }

    public void printStackTrace(PrintWriter printWriter) {
        printWriter.println(this.toString());
        StackTraceElement[] stackTraceElementArray = this.getStackTraceImpl();
        int n = 0;
        while (n < stackTraceElementArray.length) {
            printWriter.println("\tat " + stackTraceElementArray[n]);
            ++n;
        }
    }

    public String toString() {
        String string = this.getLocalizedMessage();
        String string2 = this.getClass().getName();
        if (string == null) {
            return string2;
        }
        return new StringBuffer(string2.length() + 2 + string.length()).append(string2).append(": ").append(string).toString();
    }
}

