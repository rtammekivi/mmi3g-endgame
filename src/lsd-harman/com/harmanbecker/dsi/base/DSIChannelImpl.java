/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.base;

import com.harmanbecker.dsi.base.DSIChannel;
import com.harmanbecker.dsi.base.DSIDecoderPool;
import com.harmanbecker.dsi.base.DSIDecoderThread;
import com.harmanbecker.dsi.base.DSILog;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIProperties;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.Transport;
import java.io.BufferedInputStream;
import java.io.ByteArrayOutputStream;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.InterruptedIOException;
import java.io.StringWriter;
import java.util.Arrays;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;

public class DSIChannelImpl
extends Thread
implements DSIChannel {
    public static final int INITIAL_RECEIVEBUFFERSIZE = 4096;
    public static final int INITIAL_SENDBUFFERSIZE = 4096;
    private static final int MAX_FATAL_EXC_COUNT = 20;
    private StringWriter diagnosticValues = new StringWriter();
    private int useDiagnose = -1;
    private int loglevel = -1;
    private ByteArrayOutputStream outByteArray;
    private DataOutputStream dataOut;
    private Transport transport;
    private DSIDecoderPool decoders;
    private int logPackets = -1;
    public static int trialCounter = DSIProperties.getPropertyTrialCounter(20);
    protected static final int TRIALCOUNTER_DEFAULT = 20;
    public static long trialTimeout = DSIProperties.getPropertyTrialTimeout(5000L);
    protected static final long TRIALTIMEOUT_DEFAULT = 5000L;
    protected static final long WAITFORDATA = 100L;
    private int channelState;
    protected DSIManager manager;

    private boolean isLogPackets() {
        if (-1 == this.logPackets) {
            this.logPackets = DSIProperties.getLogPackets() ? 1 : 0;
        }
        return 1 == this.logPackets;
    }

    public void scheduleReceivedMessageForProcessing(DSIStream dSIStream) throws DSIFatalException {
        try {
            DSIDecoderThread dSIDecoderThread = this.decoders.getDecoderThread(dSIStream.getComponentType(), dSIStream.getInstanceNumber());
            dSIDecoderThread.addStream(dSIStream);
        }
        catch (NullPointerException nullPointerException) {
            throw new DSIFatalException("failed scheduling received message - no decoder pool created or no decoding thread for ct:" + dSIStream.getComponentType() + "/inst:" + dSIStream.getInstanceNumber() + " found!");
        }
    }

    public DSIChannelImpl(DSIManager dSIManager, Transport transport) {
        super("DSIChannel");
        this.manager = dSIManager;
        this.decoders = null;
        this.addDiagnose("init channel");
        this.setChannelState(2);
        this.setChannelPriority();
        this.transport = transport;
        this.outByteArray = new ByteArrayOutputStream(4096);
        this.dataOut = new DataOutputStream(this.outByteArray);
        DSINonFatalException dSINonFatalException = null;
        try {
            this.transport.open();
            this.setChannelState(3);
            if (DSILog.checkLogLevelDebug(this.getLogLevel())) {
                DSILog.getInstance().DEBUG("opened transport " + this.transport.toString());
            }
        }
        catch (DSINonFatalException dSINonFatalException2) {
            dSINonFatalException = dSINonFatalException2;
        }
        if (dSINonFatalException != null) {
            this.setChannelState(1);
            DSILog.getInstance().ERROR("Cannot open Transport: " + dSINonFatalException.getMessage());
        }
    }

    protected void addDiagnose(String string) {
        if (-1 == this.useDiagnose) {
            if (DSIProperties.useDiagnose1()) {
                this.useDiagnose = 1;
            } else {
                this.useDiagnose = 0;
            }
        }
        if (1 == this.useDiagnose) {
            if (40000 > this.diagnosticValues.toString().length()) {
                this.diagnosticValues.write(System.currentTimeMillis() + "," + string + "\n");
            } else {
                this.useDiagnose = 0;
            }
        }
    }

    public void setChannelPriority() {
        int n = DSIProperties.getPropertyChannelPriority(5);
        this.setPriority(n);
        if (DSILog.checkLogLevelDebug(this.getLogLevel())) {
            DSILog.getInstance().DEBUG("create channel connection : thread priority " + n);
        }
    }

    public void start() {
        if (DSILog.checkLogLevelDebug(this.getLogLevel())) {
            DSILog.getInstance().DEBUG("start channel thread");
        }
        this.addDiagnose("start channel (prio " + this.getPriority() + ")");
        this.decoders = new DSIDecoderPool(this);
        super.start();
    }

    public void run() {
        if (DSILog.checkLogLevelDebug(this.getLogLevel())) {
            DSILog.getInstance().DEBUG("run channel thread");
        }
        int n = 4096;
        ResizeableBufferedInputStream resizeableBufferedInputStream = null;
        try {
            resizeableBufferedInputStream = new ResizeableBufferedInputStream(this.transport.getInputStream(), n);
        }
        catch (IOException iOException) {
            DSILog.getInstance().ERROR("cannot open InputStream: " + iOException.getMessage());
            return;
        }
        int n2 = 0;
        DataInputStream dataInputStream = new DataInputStream(resizeableBufferedInputStream);
        if (3 == this.getChannelState()) {
            this.setChannelState(4);
        } else {
            DSILog.getInstance().ERROR("Warning: Channel not started!");
        }
        try {
            DSIStream dSIStream;
            while (4 == this.getChannelState() && false == this.isInterrupted()) {
                dSIStream = this.manager.getStreamFactory().getStream();
                try {
                    int n3;
                    dSIStream.readMessage(dataInputStream);
                    if (this.isLogPackets()) {
                        DSILog.getInstance().write(dSIStream.toByteArray());
                    }
                    if (DSILog.checkLogLevelDebug(this.getLogLevel()) && 0 <= dSIStream.getSizeOfPayload()) {
                        DSILog.getInstance().DEBUG("receiving stream " + dSIStream.getShortInfo() + "");
                    }
                    n3 = dSIStream.getSizeOfPayload() + dSIStream.getHeaderSize();
                    if (n < n3) {
                        n = Math.max(n << 1, n3);
                        resizeableBufferedInputStream.resize(n, true);
                    }
                    n2 = 0;
                }
                catch (DSINonFatalException dSINonFatalException) {
                    DSILog.getInstance().ERROR("NFE in read loop:" + dSINonFatalException.getMessage());
                    this.manager.getStreamFactory().dispose(dSIStream);
                    continue;
                }
                catch (IOException iOException) {
                    if (iOException instanceof InterruptedIOException) {
                    }
                    else {
                        DSILog.getInstance().ERROR("IOE in read loop: " + (iOException.getMessage() != null ? iOException.getMessage() : iOException.toString()));
                        ++n2;
                        this.handleFatalExcecption(n2);
                    }
                    this.manager.getStreamFactory().dispose(dSIStream);
                    continue;
                }
                catch (NullPointerException nullPointerException) {
                    System.err.println("NullPointerException in DSIChannelImpl::run");
                    this.manager.getStreamFactory().dispose(dSIStream);
                    continue;
                }
                catch (Throwable throwable) {
                    String string = throwable.getMessage();
                    if (null == string) {
                        string = throwable.getLocalizedMessage();
                        if (null == string) {
                            string = throwable.toString();
                        }
                    }
                    DSILog.getInstance().ERROR("exception in DSIChannelImpl.run : " + string);
                    ++n2;
                        this.handleFatalExcecption(n2);
                    this.manager.getStreamFactory().dispose(dSIStream);
                    continue;
                }
                this.scheduleReceivedMessageForProcessing(dSIStream);
            }
            this.transport.close();
        }
        catch (DSINonFatalException dSINonFatalException) {
            DSILog.getInstance().ERROR("Trouble closing Transport: " + dSINonFatalException.getMessage());
        }
        catch (DSIFatalException dSIFatalException) {
            DSILog.getInstance().ERROR(dSIFatalException.getMessage());
        }
        this.setChannelState(1);
        if (DSILog.checkLogLevelDebug(this.getLogLevel())) {
            DSILog.getInstance().DEBUG("closed transport " + this.transport.toString());
        }
    }

    public void interrupt() {
        this.setChannelState(5);
        this.addDiagnose("interrupt channel");
        if (DSILog.checkLogLevelDebug(this.getLogLevel())) {
            DSILog.getInstance().DEBUG("interrupt channel thread");
        }
        try {
            this.decoders.stop();
        }
        catch (NullPointerException nullPointerException) {
            // empty catch block
        }
        super.interrupt();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void sendStream(DSIStream dSIStream) throws DSIFatalException, DSINonFatalException {
        synchronized (this.outByteArray) {
            if (4 != this.getChannelState()) {
                throw new DSIFatalException("send stream failed - channel not running!");
            }
            if (null == this.transport) {
                throw new DSIFatalException("send stream failed - out stream null!");
            }
            if (null == dSIStream) {
                throw new DSIFatalException("send stream failed - stream is null!");
            }
            if (null == this.dataOut) {
                throw new DSIFatalException("send stream failed - out is null!");
            }
            try {
                boolean bl = false;
                do {
                    this.outByteArray.reset();
                    bl = dSIStream.encodeContent(this.dataOut);
                    if (this.isLogPackets()) {
                        DSILog.getInstance().write(this.outByteArray.toByteArray());
                    }
                    this.dataOut.flush();
                    this.outByteArray.writeTo(this.transport.getOutputStream());
                    if (DSILog.checkLogLevelDebug(this.getLogLevel())) {
                        if (258 == dSIStream.getVersion()) {
                            DSILog.getInstance().DEBUG("sending stream [ ct: " + dSIStream.getComponentType() + " inst: " + dSIStream.getInstanceNumber() + " pt: " + dSIStream.getProcessType() + " st: " + dSIStream.getSubType() + " pi: " + dSIStream.getPacketIndex() + " ps: " + dSIStream.getPacketSum() + " time: " + dSIStream.getTimeStamp() + " nbr: " + dSIStream.getNumberOfElements() + " ] ...");
                        }
                        else {
                            DSILog.getInstance().DEBUG("sending stream [ ct: " + dSIStream.getComponentType() + " inst: " + dSIStream.getInstanceNumber() + " pt: " + dSIStream.getProcessType() + " st: " + dSIStream.getSubType() + " nbr: " + dSIStream.getNumberOfElements() + " ] ...");
                        }
                    }
                } while (!bl);
            }
            catch (IOException iOException) {
                throw new DSIFatalException("send stream failed by IOException : " + iOException.getMessage());
            }
        }
    }

    public final int getChannelState() {
        return this.channelState;
    }

    public final void setChannelState(int n) {
        if (DSILog.checkLogLevelDebug(this.getLogLevel())) {
            DSILog.getInstance().DEBUG("set channel state to " + n);
        }
        this.channelState = n;
    }

    protected void delay(long l) {
        try {
            Thread.sleep(l);
        }
        catch (InterruptedException interruptedException) {
            // empty catch block
        }
    }

    public void setManager(DSIManager dSIManager) {
        this.manager = dSIManager;
    }

    protected void log(int n, String string) {
        try {
            DSILog.getInstance().write(n, "JDSI_Channel", string);
        }
        catch (NullPointerException nullPointerException) {
            if (1 == n) {
                System.err.println(string);
            } else {
                System.out.println(string);
            }
        }
    }

    protected void handleFatalExcecption(int n) {
        if (n > 20) {
            DSILog.getInstance().ERROR("Reached 20 consecutive Exceptions, setting channel state to ERROR");
            this.setChannelState(7);
        }
    }

    public String toString() {
        try {
            StringWriter stringWriter = new StringWriter();
            stringWriter.write("channel information (prio " + this.getPriority() + ");");
            stringWriter.write(this.decoders.toString() + ";");
            return stringWriter.toString();
        }
        catch (NullPointerException nullPointerException) {
            return "";
        }
    }

    public String getDiagnosticValues() {
        return this.diagnosticValues.toString();
    }

    protected int getLogLevel() {
        if (this.loglevel == -1) {
            this.loglevel = DSIProperties.getLogLevel();
        }
        return this.loglevel;
    }

    static class ResizeableBufferedInputStream
    extends BufferedInputStream {
        ResizeableBufferedInputStream(InputStream inputStream, int n) {
            super(inputStream, n);
        }

        public void resize(int n, boolean bl) {
            if (n > this.buf.length) {
                byte[] byArray = new byte[n];
                if (bl) {
                    System.arraycopy((Object)this.buf, 0, (Object)byArray, 0, this.count);
                }
                this.buf = byArray;
            }
        }

        public void clear() {
            this.count = 0;
            this.pos = 0;
            this.markpos = -1;
            this.marklimit = 0;
            int n = Math.min(this.buf.length, 4);
            Arrays.fill(this.buf, 0, n, (byte)0);
        }
    }
}

