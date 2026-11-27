// 
// Decompiled by Procyon v0.6.0
// 

package fi.hybrid.commons;

import java.io.UnsupportedEncodingException;
import java.util.Enumeration;
import fi.hybrid.commons.configuration.Config;
import java.util.Vector;

public final class HGContext
{
    private static final int CMDBUFFER_SIZE = 256;
    private static final int MAX_COMMAND_SIZE = 3;
    private static final int CMD_THROW_EXCEPTION = 0;
    private static final int CMD_CREATE_PROXY = 1;
    private static final int CMD_ADD_REFERENCE = 2;
    private static final int CMD_DELETE_REFERENCE = 3;
    private static final int CMD_NOP_TWO_PARAMS = 4;
    private static final int CMD_DESTROY_PROXY = 5;
    private static final int CMD_MAX = 6;
    private static final int[] commandSizes;
    public static final int LIBRARY_JSR184 = 0;
    public static final int LIBRARY_JSR226 = 1;
    public static final int LIBRARY_JSR239 = 2;
    public static final int LIBRARY_HWG = 3;
    public static final int LIBRARY_A2DG = 4;
    public static final int LIBRARY_TEST1 = 5;
    public static final int LIBRARY_TEST2 = 6;
    public static final int LIBRARY_LAST = 7;
    private static final int NO_EXCEPTION = 0;
    private static final int NULL_POINTER_EXCEPTION = 1;
    private static final int ILLEGAL_ARGUMENT_EXCEPTION = 2;
    private static final int OUT_OF_MEMORY_ERROR = 3;
    private static final int ILLEGAL_STATE_EXCEPTION = 4;
    private static final int ARRAY_INDEX_OUT_OF_BOUNDS_EXCEPTION = 5;
    private static final int RUNTIME_EXCEPTION = 6;
    private static final int INDEX_OUT_OF_BOUNDS_EXCEPTION = 7;
    private static final int ARITHMETIC_EXCEPTION = 8;
    private static final int BUILD_ID = -1;
    private int[] version;
    NativeProxy peer;
    private Vector[] classProxies;
    NativeHandleHash handleHash;
    private CommandStream commandStream;
    private int[] currCmd;
    private static HGContext theInstance;
    private PlatformSpecific platform;
    private ProfileSpecific profile;
    private static final String NATIVEPROXY_PROPERTY = "hybrid.nativeProxy.class";
    
    private HGContext() {
        this.version = new int[3];
        this.platform = (PlatformSpecific)getPropertyAsInstance("hybrid.platform.class");
        this.profile = (ProfileSpecific)getPropertyAsInstance("hybrid.profile.class");
        if (this.platform != null) {
            this.platform.initialize();
        }
        if (!getVersion(-1, this.version)) {
            throw new RuntimeException("HGJ: java and native libraries out of sync");
        }
        final int create = create();
        if (create == 0) {
            throw new OutOfMemoryError();
        }
        this.peer = this.createNativeProxyInstance(create, -1);
        this.classProxies = new Vector[7];
        this.handleHash = new NativeHandleHash();
        this.commandStream = new CommandStream();
    }
    
    private static native boolean getVersion(final int p0, final int[] p1);
    
    private static native int create();
    
    private NativeProxy createNativeProxyInstance(final int n, final int n2) {
        final NativeProxy nativeProxy = (NativeProxy)getPropertyAsInstance("hybrid.nativeProxy.class");
        if (nativeProxy == null) {
            throw new RuntimeException("HGJ: Can't instantiate critical classes");
        }
        nativeProxy.init(n, this, n2);
        return nativeProxy;
    }
    
    public static String getPropertyAsString(final String s) {
        return Config.getPropertyAsString(s);
    }
    
    public static Object getPropertyAsInstance(final String s) {
        try {
            return Config.getPropertyAsInstance(s);
        }
        catch (final Exception ex) {
            return null;
        }
    }
    
    public static HGContext getInstance() {
        synchronized (fi.hybrid.commons.HGContext.class) {
            if (HGContext.theInstance == null) {
                HGContext.theInstance = new HGContext();
            }
            return HGContext.theInstance;
        }
    }
    
    public ProfileSpecific getProfileSpecific() {
        if (this.profile == null) {
            throw new RuntimeException("HGJ: no profile implementation found");
        }
        return this.profile;
    }
    
    public static void shutdown() {
        synchronized (fi.hybrid.commons.HGContext.class) {
            if (HGContext.theInstance != null) {
                final PlatformSpecific platform = HGContext.theInstance.platform;
                HGContext.theInstance = null;
                if (platform != null) {
                    platform.deinitialize();
                }
            }
        }
    }
    
    public static void setMallocFailPattern(final int[] array) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            if (HGContext.theInstance != null && !setMallocFailPattern(HGContext.theInstance.peer.handle, array)) {
                throw new OutOfMemoryError();
            }
        }
    }
    
    private static native boolean setMallocFailPattern(final int p0, final int[] p1);
    
    public int getVersionMajor() {
        return this.version[0];
    }
    
    public int getVersionMinor() {
        return this.version[1];
    }
    
    public int getVersionPatch() {
        return this.version[2];
    }
    
    public int getHandle() {
        return this.peer.handle;
    }
    
    public TargetManager createTargetManager() {
        if (this.profile == null) {
            throw new RuntimeException("HGJ: no profile implementation found");
        }
        return new TargetManager(this.profile);
    }
    
    public void registerClassProxy(final int n, final ClassProxy classProxy) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            if (this.classProxies[n] == null) {
                this.classProxies[n] = new Vector();
            }
            this.classProxies[n].addElement(classProxy);
        }
    }
    
    public void unregisterClassProxies(final int n) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            this.classProxies[n] = null;
        }
    }
    
    public NativeProxy getNativeProxy(final Object o, final int n) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            final Enumeration elements = this.classProxies[n].elements();
            while (elements.hasMoreElements()) {
                final NativeProxy nativeProxy = ((ClassProxy)elements.nextElement()).getNativeProxy(o);
                if (nativeProxy != null) {
                    return nativeProxy;
                }
            }
            return null;
        }
    }
    
    public void returnFromNative() {
        synchronized (fi.hybrid.commons.HGContext.class) {
            final boolean processCommands = this.processCommands();
            this.peer.clearReferences();
            if (processCommands) {
                this.throwException();
            }
        }
    }
    
    public NativeProxy returnFromNative(final int n) {
        synchronized (fi.hybrid.commons.HGContext.class) {
            final boolean processCommands = this.processCommands();
            final NativeProxy find = this.handleHash.find(n);
            this.peer.clearReferences();
            if (processCommands) {
                this.throwException();
            }
            return find;
        }
    }
    
    public void returnFromNative(final int[] array, final NativeProxy[] array2) {
        if (array == null || array2 == null) {
            throw new NullPointerException();
        }
        if (array.length != array2.length) {
            throw new IllegalArgumentException();
        }
        synchronized (fi.hybrid.commons.HGContext.class) {
            final boolean processCommands = this.processCommands();
            for (int i = 0; i < array.length; ++i) {
                array2[i] = this.handleHash.find(array[i]);
            }
            this.peer.clearReferences();
            if (processCommands) {
                this.throwException();
            }
        }
    }
    
    Object createJavaPeer(final NativeProxy nativeProxy, final int n, final int n2) {
        final Enumeration elements = this.classProxies[n2].elements();
        while (elements.hasMoreElements()) {
            final Object instance = ((ClassProxy)elements.nextElement()).createInstance(n, nativeProxy);
            if (instance != null) {
                return instance;
            }
        }
        return null;
    }
    
    private boolean processCommands() {
        boolean b = false;
        this.commandStream.commandsAdded();
        while (true) {
            if (this.currCmd == null) {
                this.currCmd = this.commandStream.readCommand();
                if (this.currCmd == null) {
                    return b;
                }
            }
            switch (this.currCmd[0] & 0xF) {
                case 0: {
                    b = true;
                    break;
                }
                case 1: {
                    final NativeProxy nativeProxyInstance = this.createNativeProxyInstance(this.currCmd[1], this.currCmd[0] >> 4);
                    this.peer.addReference(nativeProxyInstance);
                    this.handleHash.add(nativeProxyInstance);
                    break;
                }
                case 2: {
                    final NativeProxy find = this.handleHash.find(this.currCmd[1]);
                    final NativeProxy find2 = this.handleHash.find(this.currCmd[2]);
                    if (find != null && find2 != null) {
                        find.addReference(find2);
                    }
                    break;
                }
                case 3: {
                    final NativeProxy find3 = this.handleHash.find(this.currCmd[1]);
                    final NativeProxy find4 = this.handleHash.find(this.currCmd[2]);
                    if (find3 != null && find4 != null) {
                        this.peer.addReference(find4);
                        find3.removeReference(find4);
                    }
                    break;
                }
                case 4: {
                    break;
                }
                case 5: {
                    final NativeProxy find5 = this.handleHash.find(this.currCmd[1]);
                    if (find5 != null) {
                        this.handleHash.remove(find5);
                        find5.clearReferences();
                        find5.handle = -1;
                    }
                    break;
                }
                default: {
                    throw new RuntimeException("HGJ: stream error");
                }
            }
            this.currCmd = null;
        }
    }
    
    private void throwException() {
        final int exceptionType = getExceptionType(this.peer.handle);
        if (exceptionType == 0) {
            return;
        }
        String string = null;
        final int exceptionMessageSize = getExceptionMessageSize(this.peer.handle);
        if (exceptionMessageSize > 0) {
            final byte[] array = new byte[exceptionMessageSize];
            if (!getExceptionMessage(this.peer.handle, array)) {
                throw new OutOfMemoryError();
            }
            try {
                string = new String(array, "UTF-8");
            }
            catch (final UnsupportedEncodingException ex) {
                string = "HGJ: corrupt exception message";
            }
        }
        if (exceptionType < 256) {
            switch (exceptionType) {
                case 1: {
                    throw new NullPointerException(string);
                }
                case 2: {
                    throw new IllegalArgumentException(string);
                }
                case 3: {
                    throw new OutOfMemoryError(string);
                }
                case 4: {
                    throw new IllegalStateException(string);
                }
                case 5: {
                    throw new ArrayIndexOutOfBoundsException(string);
                }
                case 6: {
                    throw new RuntimeException(string);
                }
                case 7: {
                    throw new IndexOutOfBoundsException(string);
                }
                case 8: {
                    throw new ArithmeticException(string);
                }
                default: {
                    throw new RuntimeException("HGJ: undefined exception type");
                }
            }
        }
        else {
            Object javaPeer = null;
            if (string == null) {
                final int exceptionDetails = getExceptionDetails(this.peer.handle);
                if (exceptionDetails != 0) {
                    final boolean processCommands = this.processCommands();
                    final NativeProxy find = this.handleHash.find(exceptionDetails);
                    this.peer.clearReferences();
                    if (processCommands) {
                        throw new RuntimeException("HGJ: internal error");
                    }
                    javaPeer = find.getJavaPeer();
                    string = javaPeer.toString();
                }
            }
            if (javaPeer != null && javaPeer instanceof RuntimeException) {
                throw (RuntimeException)javaPeer;
            }
            throw new HGException(exceptionType, string, javaPeer);
        }
    }
    
    private static native int fetchCmds(final int p0, final int[] p1, final int p2, final int p3);
    
    private static native int getExceptionType(final int p0);
    
    private static native int getExceptionMessageSize(final int p0);
    
    private static native boolean getExceptionMessage(final int p0, final byte[] p1);
    
    private static native int getExceptionDetails(final int p0);
    
    
    static {
        commandSizes = new int[] { 1, 2, 3, 3, 3, 2 };
    }
    
    private final class CommandStream
    {
        private int[] command;
        private int[] buffer;
        private int pos;
        private int length;
        private boolean mightHaveMore;
        
        public CommandStream() {
            this.command = new int[3];
            this.buffer = new int[256];
        }
        
        public void commandsAdded() {
            this.mightHaveMore = true;
        }
        
        public int[] readCommand() {
            if (this.pos + 3 > this.length && this.mightHaveMore) {
                if (this.pos < this.length) {
                    System.arraycopy(this.buffer, this.pos, this.buffer, 0, this.length - this.pos);
                }
                this.length -= this.pos;
                this.pos = 0;
                final int access$000 = fetchCmds(HGContext.this.peer.handle, this.buffer, this.length, 256 - this.length);
                if (access$000 < 0) {
                    throw new OutOfMemoryError();
                }
                this.length += access$000;
                this.mightHaveMore = (this.length == 256);
            }
            if (this.pos == this.length) {
                return null;
            }
            if (this.pos > this.length || (this.buffer[this.pos] & 0xF) >= 6) {
                throw new RuntimeException("HGJ: stream error");
            }
            final int n = HGContext.commandSizes[this.buffer[this.pos] & 0xF];
            if (this.pos + n > this.length) {
                throw new RuntimeException("HGJ: stream error");
            }
            System.arraycopy(this.buffer, this.pos, this.command, 0, n);
            this.pos += n;
            return this.command;
        }
    }
}
