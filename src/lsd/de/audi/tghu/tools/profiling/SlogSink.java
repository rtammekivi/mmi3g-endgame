/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tools.profiling;

import de.audi.atip.log.AbstractLogSink;
import de.audi.atip.log.LogEntry;
import de.audi.atip.log.LogSink;
import java.io.ByteArrayOutputStream;
import java.io.DataOutputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.util.HashMap;
import java.util.Map;

public class SlogSink
extends AbstractLogSink
implements LogSink {
    private static final int MAX_BUFFER = 160;
    int[] intHeader = new int[]{13, 1, 0x100001};
    private FileOutputStream slog;
    private boolean writerReady;

    public SlogSink() {
        if (System.getProperty("os.arch").equals("sh4")) {
            this.intHeader[0] = this.convertToLittleEndian(this.intHeader[0]);
            this.intHeader[1] = this.convertToLittleEndian(this.intHeader[1]);
            this.intHeader[2] = this.convertToLittleEndian(this.intHeader[2]);
        }
        this.addDefaultSettings(this.getConfiguration());
        this.openSlogDevice();
    }

    private Map addDefaultSettings(Map map) {
        if (map.get("all") == null) {
            map.put("all", new Integer(1000));
        }
        if (map.get("Benchmark") == null) {
            map.put("Benchmark", new Integer(100000000));
        }
        if (map.get("Profiling") == null) {
            map.put("Profiling", new Integer(100000000));
        }
        if (map.get("Ext.Benchmark") == null) {
            map.put("Ext.Benchmark", new Integer(100000000));
        }
        if (map.get("Ext.Profiling") == null) {
            map.put("Ext.Profiling", new Integer(100000000));
        }
        return map;
    }

    public void setConfiguration(HashMap hashMap) {
        super.setConfiguration(this.addDefaultSettings(hashMap));
    }

    public void writeLog(LogEntry logEntry) {
        if (this.writerReady) {
            ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
            DataOutputStream dataOutputStream = new DataOutputStream(byteArrayOutputStream);
            try {
                dataOutputStream.writeInt(this.intHeader[0]);
                dataOutputStream.writeInt(this.intHeader[1]);
                dataOutputStream.writeInt(this.intHeader[2]);
                if (logEntry.getChannelName().equals("Ext.Benchmark")) {
                    dataOutputStream.writeBytes("BENCHMARK: ");
                } else if (logEntry.getChannelName().equals("Ext.Profiling")) {
                    dataOutputStream.writeBytes("STRT_MP: ");
                } else {
                    dataOutputStream.writeBytes("[");
                    dataOutputStream.writeBytes("" + logEntry.getTimeStamp());
                    dataOutputStream.writeBytes("] ");
                }
                String string = logEntry.getMsg();
                if (string.length() > 160) {
                    dataOutputStream.writeBytes(string.substring(0, 160));
                    dataOutputStream.writeBytes(" ...");
                } else {
                    dataOutputStream.writeBytes(string);
                }
                dataOutputStream.write(0);
                byte[] byArray = byteArrayOutputStream.toByteArray();
                this.slog.write(byArray);
                this.slog.flush();
            }
            catch (IOException iOException) {
                iOException.printStackTrace();
            }
        }
    }

    protected void deinit() {
        this.writerReady = false;
        try {
            this.slog.flush();
            this.slog.close();
        }
        catch (IOException iOException) {
            iOException.printStackTrace();
        }
    }

    private int convertToLittleEndian(int n) {
        int n2 = n & 0xFF;
        int n3 = n >> 8 & 0xFF;
        int n4 = n >> 16 & 0xFF;
        int n5 = n >> 24 & 0xFF;
        return n2 << 24 | n3 << 16 | n4 << 8 | n5;
    }

    private void openSlogDevice() {
        try {
            this.slog = new FileOutputStream("/dev/slog", true);
        }
        catch (IOException iOException) {
            this.writerReady = false;
            iOException.printStackTrace();
            return;
        }
        this.writerReady = true;
    }
}

