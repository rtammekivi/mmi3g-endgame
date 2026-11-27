/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.base;

public class DSIDiagnose {
    private StreamDebugData[] rcvBuffer;
    private int rcvBufferCounter;

    public DSIDiagnose(int n) {
        this.rcvBuffer = new StreamDebugData[n];
        this.rcvBufferCounter = -1;
    }

    protected void setRcvBufferEntry(short s, short s2, short s3, long l) {
        if (null != this.rcvBuffer) {
            ++this.rcvBufferCounter;
            if (this.rcvBuffer.length <= this.rcvBufferCounter) {
                this.rcvBufferCounter = 0;
            }
            if (null == this.rcvBuffer[this.rcvBufferCounter]) {
                this.rcvBuffer[this.rcvBufferCounter] = new StreamDebugData();
            }
            this.rcvBuffer[this.rcvBufferCounter].componentType = s;
            this.rcvBuffer[this.rcvBufferCounter].processType = s2;
            this.rcvBuffer[this.rcvBufferCounter].subType = s3;
            this.rcvBuffer[this.rcvBufferCounter].timeStart = l;
            this.rcvBuffer[this.rcvBufferCounter].timeEnd = 0L;
        }
    }

    protected void updateRcvBufferEntry(long l) {
        if (null != this.rcvBuffer) {
            this.rcvBuffer[this.rcvBufferCounter].timeEnd = l;
        }
    }

    public String[] getRcvBuffer() {
        if (-1 == this.rcvBufferCounter) {
            return null;
        }
        String[] stringArray = new String[this.rcvBuffer.length];
        int n;
        for (int i = 0; i < this.rcvBuffer.length; ++i) {
            n = this.rcvBufferCounter + i;
            n %= this.rcvBuffer.length;
            if (null != this.rcvBuffer[n]) {
                stringArray[i] = String.valueOf(this.rcvBuffer[n].componentType) + "," + String.valueOf(this.rcvBuffer[n].processType) + "," + String.valueOf(this.rcvBuffer[n].subType) + "," + String.valueOf(this.rcvBuffer[n].timeStart) + "," + String.valueOf(this.rcvBuffer[n].timeEnd);
            } else {
                stringArray[i] = "empty entry";
            }
        }
        return stringArray;
    }

    static class StreamDebugData {
        short componentType;
        short processType;
        short subType;
        long timeStart;
        long timeEnd;
        boolean handled;

        StreamDebugData() {
        }
    }
}

