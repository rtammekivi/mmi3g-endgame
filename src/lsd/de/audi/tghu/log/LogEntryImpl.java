// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.log;

import java.io.InputStream;
import de.audi.atip.util.ByteArrayData;
import de.audi.atip.error.FatalSystemError;
import org.osgi.framework.BundleException;
import java.util.List;
import java.io.OutputStream;
import java.io.PrintStream;
import de.audi.atip.sysapp.SysApp;
import java.util.Date;
import java.io.ByteArrayOutputStream;
import de.audi.atip.log.MessageFactory;
import java.text.SimpleDateFormat;
import de.audi.atip.log.LogEntry;
import de.audi.tghu.log.LogEntryFactory;
import de.audi.tghu.log.LogServImpl;

public class LogEntryImpl implements LogEntry
{
    private static final Class ByteArrayClass;
    private static final Class IntArrayClass;
    private static final Class StringArrayClass;
    private static final Class LongArrayClass;
    private static final Class ShortArrayClass;
    private static final int MAX_ARRAY = 10;
    private static final int MAX_NESTED = 5;
    private static final int MAX_ARGS = 4;
    private static final int MILLIS_IN_SECOND = 1000;
    private static final int SECONDS_IN_MINUTE = 60;
    private static final int MINUTES_IN_HOUR = 60;
    private static final int HOURS_IN_DAY = 24;
    private static final int FLAG_MASK = 7;
    private static long daynumber;
    private static SimpleDateFormat dateFormat;
    private static String formatedDay;
    private static MessageFactory msgFactory;
    private ByteArrayOutputStream outputStream;
    private String logChannelName;
    private int templatetId;
    private String template;
    private String message;
    private Throwable exception;
    private int logLevel;
    private long timeStamp;
    private long long1;
    private long long2;
    private long long3;
    private Object obj1;
    private Object obj2;
    private Object obj3;
    private Object obj4;
    private int flags;
    private int referenceCount;
    
    public LogEntryImpl() {
        long l = System.currentTimeMillis();
        daynumber = l / 1000L / 60L / 60L / 24L;
        dateFormat = new SimpleDateFormat();
        dateFormat.applyPattern("yyyy-MM-dd");
        formatedDay = dateFormat.format(new Date(l));
        this.templatetId = 0;
        this.logLevel = -1;
    }
    
    public LogEntryImpl(String string, int n, String string2, Object object, Object object2, Object object3, Object object4, long l, long l2, long l3, int n2, Throwable throwable, ByteArrayOutputStream byteArrayOutputStream) {
        long l4 = System.currentTimeMillis();
        daynumber = l4 / 1000L / 60L / 60L / 24L;
        dateFormat = new SimpleDateFormat();
        dateFormat.applyPattern("yyyy-MM-dd");
        formatedDay = dateFormat.format(new Date(l4));
        this.templatetId = 0;
        this.logLevel = -1;
        this.init(string, n, 0, string2, object, object2, object3, object4, l, l2, l3, n2, throwable, byteArrayOutputStream);
    }
    
    public LogEntryImpl(String string, int n, int n2, Object object, Object object2, Object object3, Object object4, long l, long l2, long l3, int n3, Throwable throwable, ByteArrayOutputStream byteArrayOutputStream) {
        long l4 = System.currentTimeMillis();
        daynumber = l4 / 1000L / 60L / 60L / 24L;
        dateFormat = new SimpleDateFormat();
        dateFormat.applyPattern("yyyy-MM-dd");
        formatedDay = dateFormat.format(new Date(l4));
        this.templatetId = 0;
        this.logLevel = -1;
        this.init(string, n, n2, null, object, object2, object3, object4, l, l2, l3, n3, throwable, byteArrayOutputStream);
    }
    
    public static void setMessageFactory(final MessageFactory msgFactory) {
        LogEntryImpl.msgFactory = msgFactory;
    }
    
    private void setTemplate(final String template) {
        this.template = template;
    }
    
    private String getTemplate() {
        if (this.template == null) {
            this.setTemplate(LogEntryImpl.msgFactory.getTemplate(this.templatetId));
        }
        return this.template;
    }
    
    public LogEntryImpl init(final String logChannelName, final int logLevel, final int templatetId, final String template, final Object obj1, final Object obj2, final Object obj3, final Object obj4, final long long1, final long long2, final long long3, final int flags, final Throwable exception, final ByteArrayOutputStream outputStream) {
        this.timeStamp = SysApp.getCurrentTime();
        this.message = null;
        this.logChannelName = logChannelName;
        this.logLevel = logLevel;
        this.templatetId = templatetId;
        this.setTemplate(template);
        this.obj1 = obj1;
        this.obj2 = obj2;
        this.obj3 = obj3;
        this.obj4 = obj4;
        this.long1 = long1;
        this.long2 = long2;
        this.long3 = long3;
        this.flags = flags;
        this.exception = exception;
        this.outputStream = outputStream;
        this.referenceCount = 1;
        return this;
    }
    
    private void cleanArgs() {
        this.message = null;
        this.obj1 = null;
        this.obj2 = null;
        this.obj3 = null;
        this.obj4 = null;
        this.exception = null;
        this.message = null;
        this.logChannelName = null;
        this.outputStream = null;
        this.referenceCount = 0;
    }
    
    public String getChannelName() {
        return this.logChannelName;
    }
    
    public Throwable getException() {
        return this.exception;
    }
    
    public void printFormatedTimestamp(final PrintStream printStream) {
        long daynumber = this.timeStamp;
        final int n = (int)(daynumber % 1000L);
        daynumber /= 1000L;
        final int n3 = (int)(daynumber % 60L);
        daynumber /= 60L;
        final int n5 = (int)(daynumber % 60L);
        daynumber /= 60L;
        final int n7 = (int)(daynumber % 24L);
        daynumber /= 24L;
        final String formatedDay;
        synchronized (LogEntryImpl.formatedDay) {
            if (LogEntryImpl.daynumber != daynumber) {
                LogEntryImpl.daynumber = daynumber;
                LogEntryImpl.formatedDay = LogEntryImpl.dateFormat.format(new Date(this.timeStamp));
            }
            formatedDay = LogEntryImpl.formatedDay;
        }
        printStream.print(formatedDay);
        printStream.print(" ");
        if (n7 < 10) {
            printStream.print("0");
        }
        printStream.print(n7);
        printStream.print(":");
        if (n5 < 10) {
            printStream.print("0");
        }
        printStream.print(n5);
        printStream.print(":");
        if (n3 < 10) {
            printStream.print("0");
        }
        printStream.print(n3);
        printStream.print(".");
        if (n < 100) {
            printStream.print("0");
            if (n < 10) {
                printStream.print("0");
            }
        }
        printStream.print(n);
    }
    
    public String getFormatedTimestamp() {
        final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream(23);
        final PrintStream printStream = new PrintStream(byteArrayOutputStream);
        this.printFormatedTimestamp(printStream);
        printStream.flush();
        return byteArrayOutputStream.toString();
    }
    
    public int getLevel() {
        return this.logLevel;
    }
    
    public String getLevelName() {
        switch (this.logLevel) {
            case 100000000: {
                return "DBG2 ";
            }
            case 10000000: {
                return "DEBUG";
            }
            case 1000000: {
                return "INFO ";
            }
            case 100000: {
                return "WARN ";
            }
            case 10000: {
                return "ERROR";
            }
            case 1000: {
                return "CRIT ";
            }
            default: {
                return "<" + Integer.toString(this.logLevel) + ">";
            }
        }
    }
    
    public synchronized String getMsg() {
        if (this.message == null) {
            final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
            final PrintStream printStream = new PrintStream(byteArrayOutputStream);
            this.print(printStream);
            printStream.flush();
            this.message = byteArrayOutputStream.toString();
        }
        return this.message;
    }
    
    public ByteArrayOutputStream getOutStream() {
        return this.outputStream;
    }
    
    public long getTimeStamp() {
        return this.timeStamp;
    }
    
    public void closeEntry() {
        synchronized (this) {
            --this.referenceCount;
            if (this.referenceCount > 0) {
                return;
            }
        }
        this.cleanArgs();
        LogEntryFactory.returnLogEntry(this);
    }
    
    public synchronized void occupyEntry() {
        ++this.referenceCount;
    }
    
    private long getLong(final int n) {
        int n2 = 0;
        for (int flags = this.flags, i = 0; i < n; ++i, flags >>= 3) {
            switch (flags & 0x7) {
                case 1:
                case 5:
                case 6: {
                    ++n2;
                    break;
                }
                default:
            }
        }
        switch (n2) {
            case 0: {
                return this.long1;
            }
            case 1: {
                return this.long2;
            }
            case 2: {
                return this.long3;
            }
            default: {
                return 0L;
            }
        }
    }
    
    private Object getObj(final int n) {
        int n2 = 0;
        for (int flags = this.flags, i = 0; i < n; ++i, flags >>= 3) {
            if ((flags & 0x7) == 0x2) {
                ++n2;
            }
        }
        switch (n2) {
            case 0: {
                return this.obj1;
            }
            case 1: {
                return this.obj2;
            }
            case 2: {
                return this.obj3;
            }
            case 3: {
                return this.obj4;
            }
            default: {
                return null;
            }
        }
    }
    
    private void appendIntArray(final PrintStream printStream, final int[] array) {
        if (array.length == 0) {
            printStream.print("[]");
        }
        else {
            String s = "[";
            for (int n = 0; n < array.length && n < 10; ++n) {
                printStream.print(s);
                printStream.print(array[n]);
                s = ", ";
            }
            if (array.length > 10) {
                printStream.print(",...]");
            }
            else {
                printStream.print("]");
            }
        }
    }
    
    private void appendShortArray(final PrintStream printStream, final short[] array) {
        if (array.length == 0) {
            printStream.print("[]");
        }
        else {
            String s = "[";
            for (int n = 0; n < array.length && n < 10; ++n) {
                printStream.print(s);
                printStream.print(array[n]);
                s = ", ";
            }
            if (array.length > 10) {
                printStream.print(",...]");
            }
            else {
                printStream.print("]");
            }
        }
    }
    
    private void appendByteArray(final PrintStream printStream, final byte[] array) {
        if (array.length == 0) {
            printStream.print("[]");
        }
        else {
            String s = "[";
            for (int n = 0; n < array.length && n < 10; ++n) {
                printStream.print(s);
                printStream.print(array[n]);
                s = ", ";
            }
            if (array.length > 10) {
                printStream.print(",...]");
            }
            else {
                printStream.print("]");
            }
        }
    }
    
    private void appendStringArray(final PrintStream printStream, final String[] array) {
        if (array.length == 0) {
            printStream.print("[]");
        }
        else {
            String s = "[\"";
            for (int n = 0; n < array.length && n < 10; ++n) {
                printStream.print(s);
                printStream.print(array[n]);
                s = "\", \"";
            }
            if (array.length > 10) {
                printStream.print("\",...]");
            }
            else {
                printStream.print("\"]");
            }
        }
    }
    
    private void appendLongArray(final PrintStream printStream, final long[] array) {
        if (array.length == 0) {
            printStream.print("[]");
        }
        else {
            String s = "[";
            for (int n = 0; n < array.length && n < 10; ++n) {
                printStream.print(s);
                printStream.print(array[n]);
                s = ", ";
            }
            if (array.length > 10) {
                printStream.print(",...]");
            }
            else {
                printStream.print("]");
            }
        }
    }
    
    private void appendList(final PrintStream printStream, final List list) {
        final int size = list.size();
        if (size == 0) {
            printStream.print("()");
        }
        else {
            String s = "(";
            for (int n = 0; n < size && n < 10; ++n) {
                final Object value = list.get(n);
                printStream.print(s);
                if (value instanceof String) {
                    printStream.print("\"");
                    printStream.print(value);
                    printStream.print("\"");
                }
                else {
                    printStream.print(value);
                }
                s = ", ";
            }
            if (size > 10) {
                printStream.print(",...)");
            }
            else {
                printStream.print(")");
            }
        }
    }
    
    private void appendArg(PrintStream printStream, int n) {
        int n2 = this.flags >> n * 3 & 7;
        switch (n2) {
            case 1: {
                printStream.print(this.getLong(n));
                break;
            }
            case 6: {
                printStream.print((char)this.getLong(n));
                break;
            }
            case 5: {
                printStream.print(Double.longBitsToDouble(this.getLong(n)));
                break;
            }
            case 2: {
                Object object = this.getObj(n);
                if (object != null) {
                    if (object.getClass() == IntArrayClass) {
                        this.appendIntArray(printStream, (int[])(Object)object);
                        break;
                    }
                    if (object.getClass() == ByteArrayClass) {
                        this.appendByteArray(printStream, (byte[])(Object)object);
                        break;
                    }
                    if (object.getClass() == StringArrayClass) {
                        this.appendStringArray(printStream, (String[])(Object)object);
                        break;
                    }
                    if (object.getClass() == LongArrayClass) {
                        this.appendLongArray(printStream, (long[])(Object)object);
                        break;
                    }
                    if (object.getClass() == ShortArrayClass) {
                        this.appendShortArray(printStream, (short[])(Object)object);
                        break;
                    }
                    if (object instanceof List) {
                        this.appendList(printStream, (List)object);
                        break;
                    }
                    printStream.print(object);
                    break;
                }
                printStream.print(object);
                break;
            }
            case 3: {
                printStream.print(true);
                break;
            }
            case 4: {
                printStream.print(false);
                break;
            }
            default: {
                printStream.print((Object)null);
            }
        }
    }
    
    public void printMessage(final PrintStream printStream) {
        int index = 0;
        int n = 0;
        char char1;
        for (int n2 = 4, i = 0; i < n2; ++i) {
            index = this.getTemplate().indexOf(37, n);
            if (index < 0) {
                break;
            }
            printStream.print(this.getTemplate().substring(n, index));
            n = index + 2;
            if (index + 1 == this.getTemplate().length()) {
                printStream.print("%");
                --n;
                break;
            }
            char1 = this.getTemplate().charAt(index + 1);
            switch (char1) {
                case 49:
                case 50:
                case 51:
                case 52: {
                    this.appendArg(printStream, char1 - '1');
                    break;
                }
                case 37: {
                    printStream.print("%");
                    ++n2;
                    break;
                }
                default: {
                    printStream.print("%");
                    --n;
                    ++n2;
                    break;
                }
            }
        }
        printStream.print(this.getTemplate().substring(n, this.getTemplate().length()));
    }
    
    private void printException(final PrintStream printStream) {
        Throwable t = this.exception;
        printStream.print(LogServImpl.versionString);
        printStream.print("\n");
        if (t.getMessage() != null) {
            printStream.print(t.getMessage());
        }
        t.printStackTrace(printStream);
        for (int n = 0; t != null && n < 5; ++n) {
            if (t instanceof BundleException) {
                t = ((BundleException)this.exception).getNestedException();
            }
            else if (t instanceof FatalSystemError) {
                t = ((FatalSystemError)this.exception).getCause();
            }
            else {
                t = null;
            }
            if (t != null) {
                printStream.println("\nNested Exception: ");
                if (t.getMessage() != null) {
                    printStream.println(t.getMessage());
                }
                t.printStackTrace(printStream);
            }
        }
    }
    
    public String toString() {
        return this.getMsg();
    }
    
    public void print(final PrintStream printStream) {
        this.printFormatedTimestamp(printStream);
        printStream.print(" ");
        printStream.print(this.getLevelName());
        printStream.print(" <");
        printStream.print(this.logChannelName);
        printStream.print("> ");
        if (this.getTemplate() != null) {
            this.printMessage(printStream);
        }
        if (this.exception != null) {
            this.printException(printStream);
        }
    }
    
    protected void setChannelName(final String logChannelName) {
        this.logChannelName = logChannelName;
    }
    
    protected void setException(final Throwable exception) {
        this.exception = exception;
    }
    
    protected void setLevel(final int logLevel) {
        this.logLevel = logLevel;
    }
    
    protected void setMsg(final String template) {
        this.setTemplate(template);
    }
    
    protected void setOutStream(final ByteArrayOutputStream outputStream) {
        this.outputStream = outputStream;
    }
    
    protected void setTimeStamp(final long timeStamp) {
        this.timeStamp = timeStamp;
    }
    
    static {
        ByteArrayClass = byte[].class;
        IntArrayClass = int[].class;
        StringArrayClass = String[].class;
        LongArrayClass = long[].class;
        ShortArrayClass = short[].class;
        LogEntryImpl.msgFactory = new MessageFactory() {
            public String getTemplate(final int n) {
                return "Undefined MsgId: " + Integer.toHexString(n);
            }
            
            public void registerTemplates(final int n, final ByteArrayData byteArrayData) {
            }
            
            public void initLogMessagesFromData(final InputStream inputStream, final int n, final String s) {
            }
            
            public void initLogMessagesFromProperties(final InputStream inputStream, final int n) {
            }
        };
    }
}
