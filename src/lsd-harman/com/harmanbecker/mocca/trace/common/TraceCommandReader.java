// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.mocca.trace.common;

import java.io.IOException;
import java.io.OutputStream;
import com.harmanbecker.mocca.trace.commands.ITraceCommandHandler;
import java.io.InputStream;

public class TraceCommandReader implements Runnable
{
    private final InputStream mStream;
    private final ITraceCommandHandler[] mCommandHandlers;
    private final OutputStream mOutput;
    
    public TraceCommandReader(final InputStream mStream, final OutputStream mOutput) {
        this.mStream = mStream;
        this.mOutput = mOutput;
        this.mCommandHandlers = new ITraceCommandHandler[16];
    }
    
    public void run() {
        try {
            while (!Thread.currentThread().isInterrupted()) {
                final byte[] array = new byte[5];
                for (int read = this.mStream.read(array, 0, 5); 5 > read && read >= 0; read += this.mStream.read(array, read, 5 - read)) {}
                if (null != this.mCommandHandlers[array[0] - 1]) {
                    this.mCommandHandlers[array[0] - 1].execute(ByteOperations.makeInt(ByteOperations.makeShort(array[1], array[2]), ByteOperations.makeShort(array[3], array[4])), this.mOutput);
                }
            }
        }
        catch (final IOException ex) {
            ex.printStackTrace();
        }
    }
    
    public void addCommandHandler(final byte b, final ITraceCommandHandler traceCommandHandler) {
        this.mCommandHandlers[b - 1] = traceCommandHandler;
    }
}
