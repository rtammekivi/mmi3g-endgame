// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.dsi.base;

import java.util.ArrayList;

public class DSIStreamFactory
{
    private int streamSequenceNumber;
    private ArrayList freeStreams;
    private ArrayList usedStreams;
    private static final int ADD_COUNT = 10;
    private static final int MAXSIZE_BYTEARRAY = 8129;
    private static final int MEMMODE_UNDEFINED = -1;
    private static final int MEMMODE_CLASSIC = 0;
    private static final int MEMMODE_KICKLARGE = 1;
    private static final int MEMMODE_NOPOOLING = 2;
    private int memMode;
    private int memSize;
    
    public DSIStreamFactory() {
        this.freeStreams = new ArrayList();
        this.usedStreams = new ArrayList();
        this.memMode = -1;
        this.memSize = 8129;
        this.loadMemMode();
    }
    
    private boolean isMemModeClassic() {
        return 0 == this.memMode;
    }
    
    private boolean isMemModeKickLarge() {
        return 1 == this.memMode;
    }
    
    private boolean isMemModeNoPooling() {
        return 2 == this.memMode;
    }
    
    private void setMemMode(final int memMode) {
        this.memMode = memMode;
    }
    
    private void setMemSize(final int memSize) {
        this.memSize = memSize;
    }
    
    public void setMemModeClassic() {
        System.out.println("stream factory memory mode : classic");
        this.setMemMode(0);
    }
    
    public void setMemModeKickLarge(final int memSize) {
        System.out.println("stream factory memory mode : kick large (" + memSize + ")");
        this.setMemMode(1);
        this.setMemSize(memSize);
    }
    
    public void setMemModeNoPooling() {
        System.out.println("stream factory memory mode : no pooling");
        this.setMemMode(2);
    }
    
    private void loadMemMode() {
        if (-1 != this.memMode) {
            return;
        }
        final String propertyMemMode = DSIProperties.getPropertyMemMode();
        if (null != propertyMemMode) {
            if (propertyMemMode.toLowerCase().startsWith("kicklarge")) {
                final int index = propertyMemMode.indexOf(":");
                if (0 < index) {
                    this.setMemModeKickLarge(Integer.parseInt(propertyMemMode.substring(index + 1)));
                }
                else {
                    this.setMemModeKickLarge(8129);
                }
            }
            else if (propertyMemMode.equalsIgnoreCase("NoPooling")) {
                this.setMemModeNoPooling();
            }
            else {
                this.setMemModeClassic();
            }
        }
        else {
            this.setMemModeClassic();
        }
    }
    
    public DSIStream getStream() {
        DSIStream dsiStream = null;
        if (this.isMemModeNoPooling()) {
            dsiStream = new DSIStream(this, this.streamSequenceNumber++);
            dsiStream.setTimeStamp(System.currentTimeMillis());
        }
        else {
            synchronized (this.freeStreams) {
                if (this.freeStreams.isEmpty()) {
                    this.refill(10);
                    if (this.freeStreams.isEmpty()) {
                        DSILog.getInstance().ERROR("DSIStreamFactory: cannot alloc DSIStream");
                        return null;
                    }
                }
                dsiStream = (DSIStream)this.freeStreams.remove(0);
                this.usedStreams.add(dsiStream);
            }
            dsiStream.setTimeStamp(System.currentTimeMillis());
        }
        return dsiStream;
    }
    
    private int getNumberOfFreeStreams() {
        if (null != this.freeStreams) {
            return this.freeStreams.size();
        }
        return 0;
    }
    
    private int getNumberOfUsedStreams() {
        if (null != this.usedStreams) {
            return this.usedStreams.size();
        }
        return 0;
    }
    
    public void dispose(final DSIStream dsiStream) {
        synchronized (this.freeStreams) {
            if (this.isMemModeClassic()) {
                this.usedStreams.remove(dsiStream);
                this.freeStreams.add(dsiStream);
            }
            else if (this.isMemModeKickLarge()) {
                this.usedStreams.remove(dsiStream);
                if (dsiStream.checkSize(this.memSize)) {
                    this.freeStreams.add(dsiStream);
                }
                else {
                    DSILog.getInstance().INFORMATION("large stream object was not reused ...");
                }
            }
        }
    }
    
    private void refill(final int n) {
        for (int i = 0; i < n; ++i) {
            this.freeStreams.add(new DSIStream(this, this.streamSequenceNumber++));
        }
    }
    
    public String toString() {
        int numberOfUsedStreams = 0;
        int numberOfFreeStreams = 0;
        synchronized (this.freeStreams) {
            numberOfUsedStreams = this.getNumberOfUsedStreams();
            numberOfFreeStreams = this.getNumberOfFreeStreams();
        }
        return "DSIStreamFactory: used=" + numberOfUsedStreams + ", free=" + numberOfFreeStreams;
    }
}
