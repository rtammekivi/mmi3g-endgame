/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.navigation.NavTraceMemoryUtilization;

public final class NavTraceMemoryUtilizationImpl
extends NavTraceMemoryUtilization
implements DSIStreamElement {
    public NavTraceMemoryUtilizationImpl() {
    }

    public NavTraceMemoryUtilizationImpl(long l, long l2, short s, int n, int n2, int n3) {
        super(l, l2, s, n, n2, n3);
    }

    public NavTraceMemoryUtilizationImpl(NavTraceMemoryUtilization navTraceMemoryUtilization) {
        super(navTraceMemoryUtilization.firstTrackpoint, navTraceMemoryUtilization.numberOfTrackpoints, navTraceMemoryUtilization.utilization, navTraceMemoryUtilization.recordingDistance, navTraceMemoryUtilization.remainingDistance, navTraceMemoryUtilization.remainingTime);
    }

    public short getComponentType() {
        return 11;
    }

    public short getElementType() {
        return 40;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.firstTrackpoint = dataInputStream.readLong();
        this.numberOfTrackpoints = dataInputStream.readLong();
        this.utilization = dataInputStream.readShort();
        this.recordingDistance = dataInputStream.readInt();
        this.remainingDistance = dataInputStream.readInt();
        this.remainingTime = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.firstTrackpoint);
        dataOutputStream.writeLong(this.numberOfTrackpoints);
        dataOutputStream.writeShort(this.utilization);
        dataOutputStream.writeInt(this.recordingDistance);
        dataOutputStream.writeInt(this.remainingDistance);
        dataOutputStream.writeInt(this.remainingTime);
        return true;
    }
}

