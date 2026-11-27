/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.log;

import de.audi.atip.log.AbstractLogChannelImpl;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.log.LogEntryFactory;
import de.audi.tghu.log.LogServImpl;
import java.io.ByteArrayOutputStream;

public class LogChannelImpl
extends AbstractLogChannelImpl
implements LogChannel {
    public void log(int n, ByteArrayOutputStream byteArrayOutputStream) {
        if (n <= this.loglevel) {
            LogServImpl.getInstance().log(LogEntryFactory.getLogEntry().init(this.name, n, 0, null, null, null, null, null, 0L, 0L, 0L, 0, null, byteArrayOutputStream));
        }
    }

    public void log(int n, String string, Object object, Object object2, Object object3, Object object4, long l, long l2, long l3, int n2, Throwable throwable) {
        if (n <= this.loglevel) {
            LogServImpl.getInstance().log(LogEntryFactory.getLogEntry().init(this.name, n, 0, string, object, object2, object3, object4, l, l2, l3, n2, throwable, null));
        }
    }

    public void log(int n, int n2, Object object, Object object2, Object object3, Object object4, long l, long l2, long l3, int n3, Throwable throwable) {
        if (n <= this.loglevel) {
            LogServImpl.getInstance().log(LogEntryFactory.getLogEntry().init(this.name, n, n2, null, object, object2, object3, object4, l, l2, l3, n3, throwable, null));
        }
    }
}

