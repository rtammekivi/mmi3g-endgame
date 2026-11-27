/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.base;

import com.harmanbecker.dsi.base.DSIChannelImpl;
import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSILog;
import com.harmanbecker.dsi.base.DSIProperties;
import com.harmanbecker.dsi.base.DSIStream;
import java.io.IOException;
import java.util.LinkedList;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import de.audi.tghu.tuner.app.MemoryListHandler;

public class DSIDecoderThread
extends Thread {
    public LinkedList receivedStreams = new LinkedList();
    public LinkedList receivedPackets = new LinkedList();
    private DSIChannelImpl parent;
    private short componentType;
    private int instanceNumber;
    private DSIListenerImpl listener = null;
    private int loglevel = -1;

    public DSIDecoderThread(DSIChannelImpl dSIChannelImpl) {
        super("DSIDecoderThread");
        this.parent = dSIChannelImpl;
        this.componentType = (short)-1;
        this.instanceNumber = -1;
        this.listener = null;
        this.setDecoderPriority();
    }

    public DSIDecoderThread(DSIChannelImpl dSIChannelImpl, short s, int n) {
        super("DSIDecoderThread:" + s);
        this.parent = dSIChannelImpl;
        this.componentType = s;
        this.instanceNumber = n;
        this.listener = dSIChannelImpl.manager.getInternalListener(s, n);
        this.setDecoderPriority();
    }

    private DSIListenerImpl getListener() {
        if (null == this.listener) {
            this.listener = this.parent.manager.getInternalListener(this.componentType, this.instanceNumber);
        }
        return this.listener;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private int findMessagePackets(DSIStream dSIStream, LinkedList linkedList, byte by) {
        DSIStream dSIStream2 = null;
        byte by2 = 0;
        byte by3 = 0;
        int n = 0;
        int n2 = 0;
        synchronized (this.receivedPackets) {
            int n3 = this.receivedPackets.size();
            for (int i = 0; i < n3; ++i) {
                dSIStream2 = (DSIStream)this.receivedPackets.get(i);
                if (null == dSIStream2) {
                    continue;
                }
                by2 = dSIStream2.getPacketIndex();
                by3 = dSIStream2.getPacketSum();
                if (by3 == by && dSIStream.getProcessType() == dSIStream2.getProcessType() && dSIStream.getSubType() == dSIStream2.getSubType()) {
                    if (by2 != n2 + 1) {
                        continue;
                    }
                    n2 = (byte)(n2 + 1);
                    linkedList.add(dSIStream2);
                    n += dSIStream2.getSizeOfPayload();
                    this.receivedPackets.remove(i);
                    --i;
                    --n3;
                }
            }
        }
        if (n2 != by - 1) {
            return 0;
        }
        return n;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private void compile(DSIStream dSIStream, byte by, byte by2) throws DSIFatalException {
        if (by == by2) {
            try {
                DSIStream dSIStream2 = null;
                LinkedList linkedList = new LinkedList();
                int n = this.findMessagePackets(dSIStream, linkedList, by);
                n += dSIStream.getSizeOfPayload();
                linkedList.add(dSIStream);
                byte[] byArray = new byte[n];
                byte[] byArray2 = null;
                int n2 = 0;
                int n3 = 1;
                for (int i = 0; i < linkedList.size(); ++i) {
                    dSIStream2 = (DSIStream)linkedList.get(i);
                    byArray2 = dSIStream2.getMessageDataWOHeader();
                    if (linkedList.size() != dSIStream2.getSumPackage()) {
                        throw new DSIFatalException("failed compiling stream : wrong number of parts (expected:" + dSIStream2.getSumPackage() + ", available:" + linkedList.size() + ")!");
                    }
                    if (n3 != dSIStream2.getActPackage()) {
                        throw new DSIFatalException("failed compiling stream : wrong index of stream part (expected:" + n3 + ", available:" + dSIStream2.getActPackage() + ")!");
                    }
                    ++n3;
                    System.arraycopy((Object)byArray2, 0, (Object)byArray, n2, byArray2.length);
                    n2 += byArray2.length;
                    if (0 != i) {
                        dSIStream2.dispose();
                    }
                }
                DSIStream dSIStream3 = (DSIStream)linkedList.get(0);
                dSIStream3.setPacketIndex((byte)1);
                dSIStream3.setPacketSum((byte)1);
                dSIStream3.setSizeOfPayload(n);
                dSIStream3.setMessageDataWOHeader(byArray);
                synchronized (this.receivedStreams) {
                    this.receivedStreams.add(dSIStream3);
                    this.receivedStreams.notify();
                }
            }
            catch (ArrayIndexOutOfBoundsException arrayIndexOutOfBoundsException) {
                String string = arrayIndexOutOfBoundsException.getMessage();
                if (null == string) {
                    string = "ArrayIndexOutOfBoundsException";
                }
                throw new DSIFatalException("failed compiling stream parts : " + string + " (perhaps one packet is lost)");
            }
        }
        else {
            synchronized (this.receivedPackets) {
                this.receivedPackets.add(dSIStream);
            }
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void addStream(DSIStream dSIStream) throws DSIFatalException {
        if (258 == dSIStream.getHeaderVersion()) {
            byte packetIndex = dSIStream.getPacketIndex();
            byte packetSum = dSIStream.getPacketSum();
            if (0 >= packetSum) {
                return;
            }
            if (0 >= packetIndex) {
                return;
            }
            if (1 == packetSum && 1 == packetIndex) {
                synchronized (this.receivedStreams) {
                    this.receivedStreams.add(dSIStream);
                    this.receivedStreams.notify();
                }
            }
            else {
                compile(dSIStream, packetIndex, packetSum);
            }
        }
        else {
            synchronized (this.receivedStreams) {
                this.receivedStreams.add(dSIStream);
                this.receivedStreams.notify();
            }
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void run() {
        DSIStream dSIStream = null;
        this.getListener();
        while (true) {
            if (5 == this.parent.getChannelState()) {
                break;
            }
            if (6 == this.parent.getChannelState()) {
                break;
            }
            synchronized (this.receivedStreams) {
                try {
                    if (!this.receivedStreams.isEmpty()) {
                        dSIStream = (DSIStream)this.receivedStreams.remove(0);
                    } else {
                        this.receivedStreams.wait();
                    }
                }
                catch (InterruptedException interruptedException) {
                    if (DSILog.checkLogLevelDebug(this.getLogLevel())) {
                        DSILog.getInstance().DEBUG(interruptedException.getMessage());
                    }
                }
                catch (ThreadDeath threadDeath) {
                    dSIStream = null;
                    break;
                }
            }
            if (null != dSIStream) {
                try {
                    if (false != dSIStream.decodeReadMessage()) {
                        if (258 == dSIStream.getHeaderVersion()) {
                            if (1 == dSIStream.getPacketIndex() && 1 == dSIStream.getPacketSum() && null != this.listener) {
                                this.listener.processStream(dSIStream);
                            }
                        }
                        else {
                            if (null != this.listener) {
                                this.listener.processStream(dSIStream);
                            }
                        }
                    }
                }
                catch (ArrayIndexOutOfBoundsException arrayIndexOutOfBoundsException) {
                    DSILog.getInstance().ERROR(arrayIndexOutOfBoundsException.getMessage());
                }
                catch (DSINonFatalException dSINonFatalException) {
                    DSILog.getInstance().ERROR("decoding payload failed - " + dSINonFatalException.getMessage());
                }
                catch (DSIFatalException dSIFatalException) {
                    DSILog.getInstance().ERROR(dSIFatalException.getMessage());
                    break;
                }
                catch (IOException iOException) {
                    DSILog.getInstance().ERROR("decoding payload failed - (IOException) " + iOException.getMessage());
                }
                catch (ThreadDeath threadDeath) {
                    break;
                }
                catch (ClassCastException classCastException) {
                    DSILog.getInstance().ERROR("class cast exception in processing received stream!");
                }
                catch (Throwable throwable) {
                    DSILog.getInstance().ERROR(throwable.getMessage());
                }
                finally {
                    dSIStream.dispose();
                    dSIStream = null;
                }
            }
        }
        if (DSILog.checkLogLevelInfo(this.getLogLevel())) {
            DSILog.getInstance().INFORMATION("DSIDecoderThread - decoder thread ct " + this.componentType + " interrupted");
        }
    }

    public short getComponentType() {
        return this.componentType;
    }

    public int getInstanceNumber() {
        return this.instanceNumber;
    }

    public void setDecoderPriority() {
        int n = 5;
        if (null != this.parent && null != this.parent.manager) {
            n = this.parent.manager.getServicePrio(this.componentType, this.instanceNumber);
        }
        this.setPriority(n);
        if (DSILog.checkLogLevelInfo(this.getLogLevel())) {
            System.out.println("decoder thread priority : " + this.componentType + ":" + this.instanceNumber + " (" + n + ")");
            if (DSILog.checkLogLevelDebug(this.getLogLevel())) {
                DSILog.getInstance().DEBUG("create decoder thread : thread priority " + n);
            }
        }
    }

    public int getQueueSize() {
        return this.receivedStreams.size();
    }

    public String toString() {
        String string = "DecoderThread[" + this.getComponentType() + ":" + this.getInstanceNumber() + ",qs:" + this.getQueueSize() + ",prio:" + this.getPriority() + "]";
        return string;
    }

    protected int getLogLevel() {
        if (this.loglevel == -1) {
            this.loglevel = DSIProperties.getLogLevel();
        }
        return this.loglevel;
    }
}

