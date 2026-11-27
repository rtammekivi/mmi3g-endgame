/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tools.profiling;

import de.audi.atip.log.AbstractLogSink;
import de.audi.atip.log.LogEntry;
import java.io.FileWriter;
import java.io.IOException;

public class TraceSink
extends AbstractLogSink {
    private static final String PATH = "/hbsystem/multicore/navi/J";
    private FileWriter writer;
    private boolean writerReady;

    public TraceSink() {
        this.openTraceFile(PATH);
        this.getConfiguration().put("App.Phone.Main", new Integer(100000000));
        this.getConfiguration().put("App.Phone.HMI", new Integer(100000000));
        this.getConfiguration().put("App.Phone.Phone", new Integer(100000000));
        this.getConfiguration().put("App.Phone.Setup", new Integer(100000000));
        this.getConfiguration().put("App.Phone.Blue", new Integer(100000000));
        this.getConfiguration().put("App.Phone.Book", new Integer(100000000));
    }

    public void writeLog(LogEntry logEntry) {
        if (this.writerReady) {
            StringBuffer stringBuffer = new StringBuffer();
            stringBuffer.append("Java_");
            stringBuffer.append(logEntry.getChannelName());
            stringBuffer.append(" ");
            stringBuffer.append(logEntry.getMsg());
            if (logEntry.getException() != null) {
                stringBuffer.append("\n");
                stringBuffer.append(logEntry.getException().toString());
            }
            stringBuffer.append("\n");
            try {
                this.writer.write(stringBuffer.toString());
                this.writer.flush();
            }
            catch (IOException iOException) {
                iOException.printStackTrace();
            }
        }
    }

    void closeTraceFile() {
        if (this.writer != null) {
            try {
                this.writer.close();
            }
            catch (IOException iOException) {
                iOException.printStackTrace();
            }
        }
    }

    void openTraceFile(String string) {
        try {
            this.writer = new FileWriter(string);
        }
        catch (IOException iOException) {
            iOException.printStackTrace();
        }
        this.writerReady = true;
    }
}

