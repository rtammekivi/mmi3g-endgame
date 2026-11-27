/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace.appender;

import de.audi.tghu.dsitrace.ITraceAppender;
import de.audi.tghu.dsitrace.ITraceAppenderDelegate;
import de.audi.tghu.dsitrace.ITraceEvent;
import de.audi.tghu.dsitrace.TraceActivator;
import de.audi.tghu.dsitrace.TraceServerLog;
import de.audi.tghu.dsitrace.appender.AppenderSkeleton;
import java.util.Enumeration;
import java.util.Properties;
import java.util.Vector;

public class AsyncAppenderDelegate
extends AppenderSkeleton
implements ITraceAppenderDelegate {
    public static final int DEFAULT_BUFFER_SIZE = 1024;
    private BoundedFIFO bf = new BoundedFIFO(1024);
    private AppenderAttachableImpl aai = new AppenderAttachableImpl();
    private Dispatcher dispatcher = new Dispatcher(this.bf, this);

    public void setBufferSize(int n) {
        this.bf.resize(n);
    }

    public int getBufferSize() {
        return this.bf.getMaxSize();
    }

    public void addAppender(ITraceAppender iTraceAppender) {
        synchronized (this.aai) {
            this.aai.addAppender(iTraceAppender);
        }
    }

    public void removeAllAppenders() {
        synchronized (this.aai) {
            this.aai.removeAllAppenders();
        }
    }

    public void removeAppender(ITraceAppender iTraceAppender) {
        synchronized (this.aai) {
            this.aai.removeAppender(iTraceAppender);
        }
    }

    public void removeAppender(String string) {
        synchronized (this.aai) {
            this.aai.removeAppender(string);
        }
    }

    protected void append(ITraceEvent iTraceEvent) {
        synchronized (this.bf) {
            this.bf.put(iTraceEvent);
            if (this.bf.wasEmpty()) {
                this.bf.notify();
            }
        }
    }

    public void activateOptions(Properties properties) throws Exception {
        this.dispatcher.start();
    }

    public void close() {
        synchronized (this) {
            if (this.closed) {
                return;
            }
            this.closed = true;
        }
        this.dispatcher.close();
        try {
            this.dispatcher.join();
        }
        catch (InterruptedException interruptedException) {
            AppenderSkeleton.logError("Got an InterruptedException while waiting for the dispatcher to finish.", interruptedException);
        }
        this.dispatcher = null;
        this.bf = null;
    }

    protected ITraceEvent handleDroppedEvents(int n) {
        String string = n + " events dropped";
        AppenderSkeleton.logWarning(string);
        return TraceActivator.createInternalEvent(string);
    }

    class AppenderAttachableImpl {
        protected Vector appenderList;

        AppenderAttachableImpl() {
        }

        public void addAppender(ITraceAppender iTraceAppender) {
            if (iTraceAppender == null) {
                return;
            }
            if (this.appenderList == null) {
                this.appenderList = new Vector(1);
            }
            if (!this.appenderList.contains(iTraceAppender)) {
                this.appenderList.addElement(iTraceAppender);
            }
        }

        public int appendLoopOnAppenders(ITraceEvent iTraceEvent) {
            int n = 0;
            ITraceAppender iTraceAppender;
            if (iTraceEvent != null && this.appenderList != null) {
                n = this.appenderList.size();
                for (int i = 0; i < n; ++i) {
                    iTraceAppender = (ITraceAppender)this.appenderList.elementAt(i);
                    iTraceAppender.doAppend(iTraceEvent);
                }
            }
            return n;
        }

        public Enumeration getAllAppenders() {
            if (this.appenderList == null) {
                return null;
            }
            return this.appenderList.elements();
        }

        public ITraceAppender getAppender(String string) {
            if (this.appenderList == null || string == null) {
                return null;
            }
            int n = this.appenderList.size();
            ITraceAppender iTraceAppender;
            for (int i = 0; i < n; ++i) {
                iTraceAppender = (ITraceAppender)this.appenderList.elementAt(i);
                if (string.equals(iTraceAppender.getName())) {
                    return iTraceAppender;
                }
            }
            return null;
        }

        public boolean isAttached(ITraceAppender iTraceAppender) {
            if (this.appenderList == null || iTraceAppender == null) {
                return false;
            }
            int n = this.appenderList.size();
            ITraceAppender iTraceAppender2;
            for (int i = 0; i < n; ++i) {
                iTraceAppender2 = (ITraceAppender)this.appenderList.elementAt(i);
                if (iTraceAppender2 == iTraceAppender) {
                    return true;
                }
            }
            return false;
        }

        public void removeAllAppenders() {
            if (this.appenderList != null) {
                int n = this.appenderList.size();
                for (int i = 0; i < n; ++i) {
                    ITraceAppender iTraceAppender = (ITraceAppender)this.appenderList.elementAt(i);
                    try {
                        iTraceAppender.close();
                        continue;
                    }
                    catch (Throwable throwable) {
                        TraceServerLog.error("Closing appender " + iTraceAppender.getName() + " failed", throwable);
                    }
                }
                this.appenderList.removeAllElements();
                this.appenderList = null;
            }
        }

        public void removeAppender(ITraceAppender iTraceAppender) {
            if (iTraceAppender == null || this.appenderList == null) {
                return;
            }
            this.appenderList.removeElement(iTraceAppender);
        }

        public void removeAppender(String string) {
            if (string == null || this.appenderList == null) {
                return;
            }
            int n = this.appenderList.size();
            for (int i = 0; i < n; ++i) {
                if (string.equals(((ITraceAppender)this.appenderList.elementAt(i)).getName())) {
                    this.appenderList.removeElementAt(i);
                    break;
                }
            }
        }
    }

    class Dispatcher
    extends Thread {
        BoundedFIFO bf;
        AppenderAttachableImpl aai;
        boolean interrupted = false;
        AsyncAppenderDelegate container;

        Dispatcher(BoundedFIFO boundedFIFO, AsyncAppenderDelegate asyncAppenderDelegate2) {
            this.bf = boundedFIFO;
            this.container = asyncAppenderDelegate2;
            this.aai = asyncAppenderDelegate2.aai;
            this.setDaemon(true);
            this.setPriority(3);
            this.setName("DSITracer-Dispatcher-" + this.getName());
        }

        void close() {
            synchronized (this.bf) {
                this.interrupted = true;
                if (this.bf.length() == 0) {
                    this.bf.notify();
                }
            }
        }

        public void run() {
            ITraceEvent iTraceEvent2;
            ITraceEvent iTraceEvent;
            while (true) {
                synchronized (this.bf) {
                    if (this.bf.length() == 0) {
                        if (this.interrupted) {
                            break;
                        }
                        try {
                            this.bf.wait();
                        }
                        catch (InterruptedException interruptedException) {
                            AppenderSkeleton.logError("The dispatcher should not be interrupted.");
                            break;
                        }
                    }
                    iTraceEvent2 = this.bf.get();
                    iTraceEvent = this.bf.getDroppedStatus();
                    if (this.bf.wasFull()) {
                        this.bf.notify();
                    }
                }
                synchronized (this.container.aai) {
                    if (this.aai != null && iTraceEvent2 != null) {
                        if (iTraceEvent != null) {
                            this.aai.appendLoopOnAppenders(iTraceEvent);
                        }
                        this.aai.appendLoopOnAppenders(iTraceEvent2);
                    }
                }
            }
            this.aai.removeAllAppenders();
        }
    }

    class BoundedFIFO {
        ITraceEvent[] buf;
        int numElements = 0;
        int first = 0;
        int next = 0;
        int maxSize;
        int dropCount = 0;

        public BoundedFIFO(int n) {
            if (n < 1) {
                throw new IllegalArgumentException("The maxSize argument (" + n + ") is not a positive integer.");
            }
            this.maxSize = n;
            this.buf = new ITraceEvent[n];
        }

        public ITraceEvent get() {
            if (this.numElements == 0) {
                return null;
            }
            ITraceEvent iTraceEvent = this.buf[this.first];
            this.buf[this.first] = null;
            if (++this.first == this.maxSize) {
                this.first = 0;
            }
            --this.numElements;
            return iTraceEvent;
        }

        public void put(ITraceEvent iTraceEvent) {
            if (this.numElements != this.maxSize) {
                this.buf[this.next] = iTraceEvent;
                if (++this.next == this.maxSize) {
                    this.next = 0;
                }
                ++this.numElements;
            } else {
                ++this.dropCount;
                if (this.dropCount == 1) {
                    AppenderSkeleton.logWarning("Start dropping events.");
                }
            }
        }

        public int getDropCount() {
            return this.dropCount;
        }

        public ITraceEvent getDroppedStatus() {
            if (this.dropCount > 0) {
                int n = this.dropCount;
                this.dropCount = 0;
                return AsyncAppenderDelegate.this.handleDroppedEvents(n);
            }
            return null;
        }

        public int getMaxSize() {
            return this.maxSize;
        }

        public boolean isFull() {
            return this.numElements == this.maxSize;
        }

        public int length() {
            return this.numElements;
        }

        int min(int n, int n2) {
            return n < n2 ? n : n2;
        }

        public synchronized void resize(int n) {
            if (n == this.maxSize) {
                return;
            }
            ITraceEvent[] iTraceEventArray = new ITraceEvent[n];
            int n2 = this.maxSize - this.first;
            n2 = this.min(n2, n);
            n2 = this.min(n2, this.numElements);
            System.arraycopy(this.buf, this.first, iTraceEventArray, 0, n2);
            int n3 = 0;
            if (n2 < this.numElements && n2 < n) {
                n3 = this.numElements - n2;
                n3 = this.min(n3, n - n2);
                System.arraycopy(this.buf, 0, iTraceEventArray, n2, n3);
            }
            this.buf = iTraceEventArray;
            this.maxSize = n;
            this.first = 0;
            this.numElements = n2 + n3;
            this.next = this.numElements;
            if (this.next == this.maxSize) {
                this.next = 0;
            }
        }

        public boolean wasEmpty() {
            return this.numElements == 1;
        }

        public boolean wasFull() {
            return this.numElements + 1 == this.maxSize;
        }
    }
}

