/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace.appender;

import de.audi.tghu.dsitrace.IErrorHandler;
import de.audi.tghu.dsitrace.ITraceEvent;
import de.audi.tghu.dsitrace.TraceServerLog;
import de.audi.tghu.dsitrace.appender.AppenderSkeleton;
import java.io.FilterWriter;
import java.io.IOException;
import java.io.OutputStream;
import java.io.OutputStreamWriter;
import java.io.Writer;
import java.util.Properties;

public class WriterAppender
extends AppenderSkeleton {
    public static final int ERR_GENERIC_FAILURE = 0;
    public static final int ERR_WRITE_FAILURE = 1;
    public static final int ERR_FLUSH_FAILURE = 2;
    public static final int ERR_CLOSE_FAILURE = 3;
    public static final int ERR_FILE_OPEN_FAILURE = 4;
    protected static final String LINE_SEP = "\n";
    protected boolean immediateFlush = true;
    protected String encoding;
    protected QuietWriter qw;

    public void setImmediateFlush(boolean bl) {
        this.immediateFlush = bl;
    }

    public boolean getImmediateFlush() {
        return this.immediateFlush;
    }

    public void activateOptions(Properties properties) {
        this.setImmediateFlush(AppenderSkeleton.toBoolean(properties.getProperty("immediateFlush"), true));
        this.setEncoding(properties.getProperty("encoding"));
    }

    public void append(ITraceEvent iTraceEvent) {
        if (!this.checkEntryConditions()) {
            return;
        }
        this.subAppend(iTraceEvent);
    }

    protected boolean checkEntryConditions() {
        if (this.closed) {
            TraceServerLog.warn("Not allowed to write to a closed appender.");
            return false;
        }
        if (this.qw == null) {
            this.errorHandler.error("No output stream or file set for the appender named [" + this.name + "].");
            return false;
        }
        return true;
    }

    public synchronized void close() {
        if (this.closed) {
            return;
        }
        this.closed = true;
        this.writeFooter();
        this.reset();
    }

    protected void closeWriter() {
        if (this.qw != null) {
            try {
                this.qw.close();
            }
            catch (IOException iOException) {
                TraceServerLog.error("Could not close " + this.qw, iOException);
            }
        }
    }

    protected OutputStreamWriter createWriter(OutputStream outputStream) {
        OutputStreamWriter outputStreamWriter = null;
        String string = this.getEncoding();
        if (string != null) {
            try {
                outputStreamWriter = new OutputStreamWriter(outputStream, string);
            }
            catch (IOException iOException) {
                TraceServerLog.warn("Error initializing output writer.");
                TraceServerLog.warn("Unsupported encoding?");
            }
        }
        if (outputStreamWriter == null) {
            outputStreamWriter = new OutputStreamWriter(outputStream);
        }
        return outputStreamWriter;
    }

    public String getEncoding() {
        return this.encoding;
    }

    public void setEncoding(String string) {
        this.encoding = string;
    }

    public synchronized void setErrorHandler(IErrorHandler iErrorHandler) {
        if (iErrorHandler == null) {
            TraceServerLog.warn("You have tried to set a null error-handler.");
        } else {
            this.errorHandler = iErrorHandler;
            if (this.qw != null) {
                this.qw.setErrorHandler(iErrorHandler);
            }
        }
    }

    public synchronized void setWriter(Writer writer) {
        this.reset();
        this.qw = new QuietWriter(writer, this.errorHandler);
        this.writeHeader();
    }

    protected void subAppend(ITraceEvent iTraceEvent) {
        try {
            iTraceEvent.writeTo(this.qw, LINE_SEP);
        }
        catch (Exception exception) {
            // empty catch block
        }
        if (this.immediateFlush) {
            this.qw.flush();
        }
    }

    public boolean requiresLayout() {
        return true;
    }

    protected void reset() {
        this.closeWriter();
        this.qw = null;
    }

    protected void writeFooter() {
    }

    protected void writeHeader() {
    }

    public class QuietWriter
    extends FilterWriter {
        protected IErrorHandler errorHandler;

        public QuietWriter(Writer writer, IErrorHandler iErrorHandler) {
            super(writer);
            this.setErrorHandler(iErrorHandler);
        }

        public void write(String string) {
            try {
                this.out.write(string);
            }
            catch (IOException iOException) {
                this.errorHandler.error("Failed to write.", iOException, 1);
            }
        }

        public void write(char[] cArray, int n, int n2) {
            try {
                this.out.write(cArray, n, n2);
            }
            catch (IOException iOException) {
                this.errorHandler.error("Failed to write.", iOException, 1);
            }
        }

        public void flush() {
            try {
                this.out.flush();
            }
            catch (IOException iOException) {
                this.errorHandler.error("Failed to flush writer,", iOException, 2);
            }
        }

        public void setErrorHandler(IErrorHandler iErrorHandler) {
            if (iErrorHandler == null) {
                throw new IllegalArgumentException("Attempted to set null ErrorHandler.");
            }
            this.errorHandler = iErrorHandler;
        }
    }
}

