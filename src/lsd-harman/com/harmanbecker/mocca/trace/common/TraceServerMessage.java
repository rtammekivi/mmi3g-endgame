// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.mocca.trace.common;

import java.io.IOException;
import java.io.DataOutputStream;
import java.io.ByteArrayOutputStream;
import java.io.OutputStream;

public class TraceServerMessage
{
    private byte mMessageType;
    private byte mMessageSubType;
    private byte[] mDataBuffer;
    
    TraceServerMessage(final byte mMessageType, final byte mMessageSubType) {
        this.mMessageType = 0;
        this.mMessageSubType = 0;
        this.mMessageType = mMessageType;
        this.mMessageSubType = mMessageSubType;
        this.mDataBuffer = new byte[0];
    }
    
    TraceServerMessage(final byte b) {
        this(b, (byte)0);
    }
    
    public void send(final OutputStream outputStream) {
        try {
            final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream(4 + this.mDataBuffer.length + 4);
            final DataOutputStream dataOutputStream = new DataOutputStream(byteArrayOutputStream);
            dataOutputStream.writeByte(this.mMessageType);
            dataOutputStream.writeByte(this.mMessageSubType);
            dataOutputStream.writeByte((byte)ByteOperations.getHiByteUnsigned((short)this.mDataBuffer.length));
            dataOutputStream.writeByte((byte)ByteOperations.getLoByteUnsigned((short)this.mDataBuffer.length));
            dataOutputStream.writeByte((byte)ByteOperations.getLoByteUnsigned((short)this.mDataBuffer.length));
            dataOutputStream.writeByte((byte)ByteOperations.getHiByteUnsigned((short)this.mDataBuffer.length));
            dataOutputStream.writeByte(0);
            dataOutputStream.writeByte(0);
            dataOutputStream.write(this.mDataBuffer);
            outputStream.write(byteArrayOutputStream.toByteArray());
        }
        catch (final IOException ex) {
            ex.printStackTrace();
        }
    }
    
    public void setDataBuffer(final byte[] mDataBuffer) {
        this.mDataBuffer = mDataBuffer;
    }
    
    public byte[] getDataBuffer() {
        return this.mDataBuffer;
    }
}
