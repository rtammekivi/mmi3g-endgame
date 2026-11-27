// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.mocca.trace.common;

import java.io.UnsupportedEncodingException;
import java.io.IOException;
import java.io.OutputStream;
import java.io.DataOutputStream;
import java.io.ByteArrayOutputStream;
import com.harmanbecker.mocca.trace.common.ByteOperations;
import com.harmanbecker.mocca.trace.common.IMessageCreator;
import com.harmanbecker.mocca.trace.common.SlogCapable;
import com.harmanbecker.mocca.trace.common.SystemUtil;
import com.harmanbecker.mocca.trace.common.TraceServerMessage;

public class MessageCreator extends SlogCapable implements IMessageCreator
{
    private static final String ERROR_MSG1 = "Java-Tracer.MessageCreator: Can't write to tmp byte stream";
    private static final String VIEWER_CHARACTER_SET = "LATIN1";
    private boolean fallback;
    private final int mProcessID;
    
    public MessageCreator(final int mProcessID) {
        this.mProcessID = mProcessID;
    }
    
    private static byte getByte(int n, int n2) {
        byte by = 0;
        by = (byte)(n >> (4 - n2 << 3) & 0xFF);
        return by;
    }
    
    public TraceServerMessage createDebugMessage(final String s, final byte b, final int n) {
        final TraceServerMessage traceServerMessage = new TraceServerMessage((byte)17, b);
        final int timeStamp = SystemUtil.getTimeStamp();
        final int currentThreadId = SystemUtil.getCurrentThreadId();
        final byte[] array = { getByte(timeStamp, 4), getByte(timeStamp, 3), getByte(timeStamp, 2), getByte(timeStamp, 1), getByte(this.mProcessID, 4), getByte(this.mProcessID, 3), getByte(this.mProcessID, 2), getByte(this.mProcessID, 1), getByte(currentThreadId, 4), getByte(currentThreadId, 3), getByte(currentThreadId, 2), getByte(currentThreadId, 1), 0, 0, (byte)ByteOperations.getLoByteUnsigned((short)ByteOperations.getLoShortUnsigned(n)), (byte)ByteOperations.getHiByteUnsigned((short)ByteOperations.getLoShortUnsigned(n)) };
        final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream(array.length + s.length() + 1);
        final DataOutputStream dataOutputStream = new DataOutputStream(byteArrayOutputStream);
        try {
            dataOutputStream.write(array);
            dataOutputStream.write(this.toBytes(s, 400));
            dataOutputStream.writeByte(0);
        }
        catch (final IOException ex) {
            this.error("Java-Tracer.MessageCreator: Can't write to tmp byte stream", ex);
            return null;
        }
        traceServerMessage.setDataBuffer(byteArrayOutputStream.toByteArray());
        return traceServerMessage;
    }
    
    public TraceServerMessage createReply(final byte b, final int n) {
        final TraceServerMessage traceServerMessage = new TraceServerMessage((byte)20, b);
        traceServerMessage.setDataBuffer(new byte[] { getByte(n, 4), getByte(n, 3), getByte(n, 2), getByte(n, 1), getByte(this.mProcessID, 4), getByte(this.mProcessID, 3), getByte(this.mProcessID, 2), getByte(this.mProcessID, 1) });
        return traceServerMessage;
    }
    
    public TraceServerMessage createProcessInfo(final String s, final int n, final boolean b) {
        final TraceServerMessage traceServerMessage = new TraceServerMessage((byte)23, (byte)0);
        final byte[] array = { getByte(this.mProcessID, 4), getByte(this.mProcessID, 3), getByte(this.mProcessID, 2), getByte(this.mProcessID, 1), getByte(n, 4), getByte(n, 3), (byte)(b ? 1 : 0) };
        final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream(array.length + s.length() + 1);
        final DataOutputStream dataOutputStream = new DataOutputStream(byteArrayOutputStream);
        try {
            dataOutputStream.write(array);
            dataOutputStream.write(this.toBytes(s, 40));
            dataOutputStream.writeByte(0);
        }
        catch (final IOException ex) {
            this.error("Java-Tracer.MessageCreator: Can't write to tmp byte stream", ex);
            return null;
        }
        traceServerMessage.setDataBuffer(byteArrayOutputStream.toByteArray());
        return traceServerMessage;
    }
    
    public TraceServerMessage createProgress(final byte b, final int n) {
        final TraceServerMessage traceServerMessage = new TraceServerMessage((byte)18, b);
        traceServerMessage.setDataBuffer(new byte[] { getByte(this.mProcessID, 4), getByte(this.mProcessID, 3), getByte(this.mProcessID, 2), getByte(this.mProcessID, 1), getByte(n, 4), getByte(n, 3), getByte(n, 2), getByte(n, 1), getByte(this.mProcessID, 4), getByte(this.mProcessID, 3), getByte(this.mProcessID, 2), getByte(this.mProcessID, 1) });
        return traceServerMessage;
    }
    
    public TraceServerMessage createScopeInfo(final byte b, final int n, final String s, final byte b2, final byte b3) {
        final TraceServerMessage traceServerMessage = new TraceServerMessage((byte)24, b);
        final byte[] array = { getByte(this.mProcessID, 4), getByte(this.mProcessID, 3), getByte(this.mProcessID, 2), getByte(this.mProcessID, 1), getByte(n, 4), getByte(n, 3), 0, 0, b2 };
        final int length = s.length();
        final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream(array.length + length + 1);
        final DataOutputStream dataOutputStream = new DataOutputStream(byteArrayOutputStream);
        try {
            dataOutputStream.write(array);
            dataOutputStream.write(this.toBytes(s, 400));
            dataOutputStream.writeByte(0);
        }
        catch (final IOException ex) {
            this.error("Java-Tracer.MessageCreator: Can't write to tmp byte stream", ex);
            return null;
        }
        traceServerMessage.setDataBuffer(byteArrayOutputStream.toByteArray());
        return traceServerMessage;
    }
    
    public TraceServerMessage createScopeInfo(final int n, final String s, final byte b, final byte b2) {
        return this.createScopeInfo((byte)0, n, s, b, b2);
    }
    
    public TraceServerMessage createLogMessage(final byte b, final int n, final String s) {
        final TraceServerMessage traceServerMessage = new TraceServerMessage((byte)38, b);
        final int timeStamp = SystemUtil.getTimeStamp();
        final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        final DataOutputStream dataOutputStream = new DataOutputStream(byteArrayOutputStream);
        try {
            dataOutputStream.writeByte(getByte(timeStamp, 4));
            dataOutputStream.writeByte(getByte(timeStamp, 3));
            dataOutputStream.writeByte(getByte(timeStamp, 2));
            dataOutputStream.writeByte(getByte(timeStamp, 1));
            dataOutputStream.writeByte(getByte(this.mProcessID, 4));
            dataOutputStream.writeByte(getByte(this.mProcessID, 3));
            dataOutputStream.writeByte(getByte(this.mProcessID, 2));
            dataOutputStream.writeByte(getByte(this.mProcessID, 1));
            dataOutputStream.writeByte((byte)ByteOperations.getLoByteUnsigned((short)ByteOperations.getLoShortUnsigned(n)));
            dataOutputStream.writeByte((byte)ByteOperations.getHiByteUnsigned((short)ByteOperations.getLoShortUnsigned(n)));
            dataOutputStream.writeByte(1);
            dataOutputStream.writeByte(0);
            if (s != null && s.length() > 0) {
                dataOutputStream.write(this.toBytes(s, 40));
                dataOutputStream.writeByte(0);
            }
            dataOutputStream.flush();
        }
        catch (final IOException ex) {
            this.error("Java-Tracer.MessageCreator: Can't write to tmp byte stream", ex);
            return null;
        }
        traceServerMessage.setDataBuffer(byteArrayOutputStream.toByteArray());
        return traceServerMessage;
    }
    
    private byte[] toBytes(final String s, final int n) {
        String substring = s;
        if (s.length() > n) {
            substring = s.substring(0, 39);
        }
        if (this.fallback) {
            return substring.getBytes();
        }
        try {
            return substring.getBytes("LATIN1");
        }
        catch (final UnsupportedEncodingException ex) {
            this.fallback = true;
            return substring.getBytes();
        }
    }
}
