// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.development.jobs;

import java.io.PrintWriter;
import java.io.PrintStream;

public class JobConfigurationException extends RuntimeException
{
    private static final long serialVersionUID = 1L;
    Throwable cause;
    
    public JobConfigurationException() {
    }
    
    public JobConfigurationException(final String s) {
        super(s);
    }
    
    public JobConfigurationException(final String s, final Throwable cause) {
        super(s);
        this.cause = cause;
    }
    
    public JobConfigurationException(final Throwable cause) {
        super(cause.toString());
        this.cause = cause;
    }
    
    public Throwable getException() {
        return this.cause;
    }
    
    public Throwable getCause() {
        return this.getException();
    }
    
    public String toString() {
        return this.getMessage();
    }
    
    public void printStackTrace() {
        this.printStackTrace(System.err);
    }
    
    public void printStackTrace(final PrintStream printStream) {
        synchronized (printStream) {
            super.printStackTrace(printStream);
            if (this.cause != null) {
                printStream.println("--- Nested Exception ---");
                this.cause.printStackTrace(printStream);
            }
        }
    }
    
    public void printStackTrace(final PrintWriter printWriter) {
        synchronized (printWriter) {
            super.printStackTrace(printWriter);
            if (this.cause != null) {
                printWriter.println("--- Nested Exception ---");
                this.cause.printStackTrace(printWriter);
            }
        }
    }
}
