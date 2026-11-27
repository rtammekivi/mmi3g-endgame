/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace.appender;

import de.audi.tghu.dsitrace.Base64;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceEvent;
import de.audi.tghu.dsitrace.Version;
import de.audi.tghu.dsitrace.appender.WriterAppender;
import java.io.OutputStreamWriter;
import java.util.Properties;

public class ConsoleAppender
extends WriterAppender {
    static final String INTERNAL_MARKER = "#__INTERNAL__ ";
    static final String STRING_ENCODING = "UTF-8";
    static String HEADER_PREFIX = "#(@) ";
    protected static final String LINE_SEP_SPECIAL = "@\n";
    protected static final String PREFIX = "?";

    public void activateOptions(Properties properties) {
        this.setWriter(new OutputStreamWriter(System.out));
        this.append(this.createInternalTraceEvent(this.getHeader()));
    }

    protected final void closeWriter() {
    }

    protected void subAppend(ITraceEvent iTraceEvent) {
        try {
            this.qw.write(PREFIX);
            iTraceEvent.writeTo(this.qw, LINE_SEP_SPECIAL);
        }
        catch (Exception exception) {
            // empty catch block
        }
        if (this.immediateFlush) {
            this.qw.flush();
        }
    }

    protected String getHeader() {
        StringBuffer stringBuffer = new StringBuffer(256);
        stringBuffer.append(HEADER_PREFIX + Version.asString() + "\n");
        stringBuffer.append(HEADER_PREFIX + Version.getDSIIntegrationInfo() + "\n");
        String[] stringArray = Version.getVersionInfo();
        if (stringArray != null) {
            for (int i = 0; i < stringArray.length; ++i) {
                stringBuffer.append(HEADER_PREFIX + stringArray[i] + "\n");
            }
        }
        return stringBuffer.toString();
    }

    protected ITraceEvent createInternalTraceEvent(String string) {
        Buffer buffer;
        String string2 = null;
        try {
            string2 = new String(Base64.encodeBase64(string.getBytes(STRING_ENCODING)), STRING_ENCODING);
        }
        catch (Throwable throwable) {
            string2 = null;
        }
        if (string2 != null) {
            buffer = new Buffer(INTERNAL_MARKER.length() + string2.length());
            buffer.append(INTERNAL_MARKER);
            buffer.append(string2);
        } else {
            buffer = new Buffer(INTERNAL_MARKER.length());
            buffer.append(INTERNAL_MARKER);
        }
        return buffer;
    }
}

