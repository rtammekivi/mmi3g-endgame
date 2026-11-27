/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.fwhmi;

import de.audi.atip.base.Framework;
import de.audi.atip.error.DumpInfoProvider;
import de.audi.atip.error.FatalSystemError;
import de.audi.atip.hmi.event.ATIPEvent;
import de.audi.atip.hmi.event.ATIPEventListener;
import de.audi.atip.hmi.event.EventSink;
import de.audi.atip.hmi.event.TimerSyncer;
import de.audi.atip.log.LogChannel;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.fwhmi.EventTrail;
import de.audi.tghu.fwhmi.FwHMI;
import java.io.PrintStream;
import java.util.ArrayList;

public class EventQueue
implements EventSink {
    private static final boolean DEBUG = false;
    private static final String DISPATCHTHEAD_PRIO = "EventDispatchThread.Prio";
    private static final long HEARTBEAT_MIN = 1000L;
    private static final long HEARTBEAT_DEFAULT = 10000L;
    private EventDispatchThread eventDispatchThread;
    protected ArrayList queue;
    protected static EventQueue instance;
    private static EventSink sink;
    protected LogChannel logChannelEventQueue;
    protected long dispatcherStarted = 0L;
    protected long nrEvents = 0L;
    protected long timeProcessing = 0L;
    protected long lastSample = 0L;
    protected long lastNrEvents = 0L;
    protected long lastTimeProcessing = 0L;
    protected long currentEventRate = 0L;
    protected long currentEventLoad = 0L;
    protected long startTime = Long.MAX_VALUE;
    protected long endTime;
    protected ATIPEvent lastEvent;
    protected ATIPEvent lastLoggedEvent;
    protected boolean blockingHardKeys;
    protected boolean blockingScreenChangeDisturbingKeys;
    Timer heartbeat;
    private long heartbeatTime = 10000L;
    private EventTrail auditTrail;

    protected EventQueue() {
        this.queue = new ArrayList(50);
        instance = this;
        TimerSyncer.setEventSink(this);
        this.logChannelEventQueue = Framework.getLogChannel("Fw.ATIPEventQueue");
        try {
            this.heartbeatTime = Long.parseLong(System.getProperty("HEARTBEAT_TIME"));
        }
        catch (Exception exception) {
            this.heartbeatTime = 10000L;
        }
        if (this.heartbeatTime < 1000L) {
            this.heartbeatTime = 1000L;
        }
        if (FwHMI.logATIPEvent == null) {
            FwHMI.logATIPEvent = Framework.getLogChannel("Fw.ATIPEvent");
        }
        this.auditTrail = new EventTrail();
        this.lastSample = System.currentTimeMillis();
        this.eventDispatchThread = new EventDispatchThread(this);
        this.eventDispatchThread.start();
        Framework.getErrorManager().registerDumpInfoProvider(new EventQueueDumpProvider());
        this.heartbeat = new Timer("Heartbeat", 10, this.logChannelEventQueue, new TimerSyncer(new TimerListener(){

            public void cancelTimer(Timer timer) {
            }

            public void fireTimer(Timer timer) {
                EventQueue.this.logChannelEventQueue.log(100000000, "Heartbeat!");
            }
        }), this.heartbeatTime, false);
        this.heartbeat.restart();
    }

    public static EventQueue getInstance() {
        if (instance == null) {
            instance = new EventQueue();
        }
        return instance;
    }

    public static EventSink getEventSink() {
        if (sink == null) {
            sink = EventQueue.getInstance();
        }
        return sink;
    }

    public static void setEventSink(EventSink eventSink) {
        sink = eventSink != null ? eventSink : EventQueue.getInstance();
    }

    public int getQueueLength() {
        return this.queue.size();
    }

    public int getEventRate() {
        return (int)this.currentEventRate;
    }

    public int getEventLoad() {
        return (int)this.currentEventLoad;
    }

    public void dumpEventQueueState(PrintStream printStream) {
        printStream.println("Event dispatcher");
        if (this.endTime == 0L) {
            printStream.print("current event: ");
            printStream.println(this.lastEvent);
            printStream.print("start time: ");
            printStream.println(this.startTime);
            printStream.print("executing for: ");
            printStream.println(System.currentTimeMillis() - this.startTime);
        } else {
            printStream.println("idle");
        }
        printStream.print("\nHardkeys: ");
        printStream.println(this.blockingHardKeys ? "blocked" : "allowed");
        printStream.print("Screen change disturbing keys: ");
        printStream.println(this.blockingScreenChangeDisturbingKeys ? "blocked" : "allowed");
        long l = System.currentTimeMillis();
        if (l > this.dispatcherStarted) {
            printStream.println("\nStatistics");
            printStream.print("dispatcher running for: ");
            printStream.print(l - this.dispatcherStarted);
            printStream.println("ms");
            printStream.print("events processed: ");
            printStream.println(this.nrEvents);
            printStream.print("total time needed: ");
            printStream.print(this.timeProcessing);
            printStream.println("ms");
            printStream.print("average load: ");
            printStream.print(this.timeProcessing * 100L / (l - this.dispatcherStarted));
            printStream.println("%");
            printStream.print("average processing time: ");
            printStream.print(this.timeProcessing / this.nrEvents);
            printStream.println("ms");
        }
    }

    public void dumpQueuedEvents(PrintStream printStream) {
        printStream.print("queued Events ");
        printStream.println(this.queue.size());
        for (int i = 0; i < this.queue.size(); ++i) {
            printStream.println((ATIPEvent)this.queue.get(i));
        }
    }

    public ATIPEvent getNextEvent() {
        synchronized (this) {
            ATIPEvent atipEvent;
            while (true) {
                if (this.queue.size() > 0) {
                    atipEvent = (ATIPEvent)this.queue.get(0);
                    this.queue.remove(0);
                    FwHMI.logATIPEvent.log(10000000, 2032425, atipEvent);
                    return atipEvent;
                }
                try {
                    FwHMI.logATIPEvent.log(10000000, 2032426);
                    this.wait();
                }
                catch (final InterruptedException ex) {
                    ex.printStackTrace();
                }
                catch (final IllegalMonitorStateException ex2) {
                    ex2.printStackTrace();
                }
            }
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public ATIPEvent peekEvent() {
        synchronized (this) {
            if (this.queue.size() > 0) {
                return (ATIPEvent)this.queue.get(0);
            }
            return null;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void postEvent(final ATIPEvent atipEvent) {
        if (atipEvent == null) {
            throw new IllegalArgumentException();
        }
        synchronized (this) {
            this.queue.add(atipEvent);
            atipEvent.setPostedNow();
            this.logChannelEventQueue.log(1000000, 2032427, atipEvent);
            this.logChannelEventQueue.log(10000000, 2032428, this.queue.size());
            this.notifyAll();
        }
    }

    protected Thread getDispatchThread() {
        return this.eventDispatchThread;
    }

    public static boolean isDispatchThread() {
        Thread thread = EventQueue.getInstance().getDispatchThread();
        Thread thread2 = Thread.currentThread();
        return thread2 == thread;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public static void invokeAndWait(Runnable runnable) throws InterruptedException {
        if (EventQueue.isDispatchThread()) {
            System.err.println("##### EventQueue.invokeAndWait(): Cannot call invokeAndWait from the event dispatcher thread!");
            return;
        }
        Object object = new Object();
        Exception exception = null;
        synchronized (object) {
            exception = EventQueue.postRunnable(runnable, object);
            object.wait();
        }
        if (exception != null) {
            System.err.println("##### EventQueue.invokeAndWait(): Exception in postRunnable:");
            exception.printStackTrace();
        }
    }

    public static void invokeLater(Runnable runnable) {
        EventQueue.postRunnable(runnable, null);
    }

    static Exception postRunnable(Runnable runnable, Object object) {
        EventQueue eventQueue = EventQueue.getInstance();
        RunnableEvent runnableEvent = new RunnableEvent(runnable, object);
        if (eventQueue != null) {
            eventQueue.postEvent(runnableEvent);
        }
        return runnableEvent.exception;
    }

    private static void processRunnableEvent(RunnableEvent runnableEvent) {
        Object object = runnableEvent.lock;
        if (object == null) {
            runnableEvent.doRun.run();
        } else {
            synchronized (object) {
                try {
                    runnableEvent.doRun.run();
                }
                catch (Exception exception) {
                    runnableEvent.exception = exception;
                }
                finally {
                    if (runnableEvent.lock != null) {
                        runnableEvent.lock.notify();
                    }
                }
            }
        }
    }

    protected void dispatchEvent(ATIPEvent aTIPEvent) {
        this.auditTrail.logEventDispatch(aTIPEvent);
        aTIPEvent.dispatch();
        this.auditTrail.logEventDone();
    }

    void eventLoop() {
        ATIPEvent aTIPEvent = null;
        this.dispatcherStarted = System.currentTimeMillis();
        while (true) {
            try {
                aTIPEvent = this.getNextEvent();
                this.dispatchEvent(aTIPEvent);
            }
            catch (Exception exception) {
                System.err.println("#####  Exception caught in event loop: " + exception + "; event loop continuing ...");
                exception.printStackTrace();
                this.logChannelEventQueue.log(10000, 2032429, (Throwable)exception);
                continue;
            }
            catch (FatalSystemError fatalSystemError) {
                System.err.println("#####  FatalSystemError caught in event loop: " + fatalSystemError + "; event loop continuing ...");
                fatalSystemError.printStackTrace();
                this.logChannelEventQueue.log(10000, 2032430, (Throwable)fatalSystemError);
                continue;
            }
            catch (Error error) {
                System.err.println("#####  Error caught in event loop: " + error + "; event loop continuing ...");
                error.printStackTrace();
                this.logChannelEventQueue.log(10000, 2032431, (Throwable)error);
                Framework.getErrorManager().handleError(error, "ERR: Error caught in event loop, event = " + aTIPEvent, 0, 0, 0);
                throw error;
            }
        }
    }

    static class EventDispatchThread
    extends Thread {
        EventQueue eventQueue;

        public EventDispatchThread(EventQueue eventQueue) {
            super("ATIP EventDispatchThread");
            this.eventQueue = eventQueue;
        }

        private int getThreadPriority(String string, int n) {
            try {
                return Integer.parseInt(System.getProperty(string));
            }
            catch (Exception exception) {
                return n;
            }
        }

        public void run() {
            Thread.currentThread().setPriority(this.getThreadPriority(EventQueue.DISPATCHTHEAD_PRIO, 6));
            this.eventQueue.eventLoop();
        }
    }

    class EventQueueDumpProvider
    implements DumpInfoProvider {
        EventQueueDumpProvider() {
        }

        public String getName() {
            return "EventQueue";
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        public void dump(PrintStream printStream, String string) {
            synchronized (EventQueue.this) {
                EventQueue.this.dumpEventQueueState(printStream);
                printStream.println();
                EventQueue.this.dumpQueuedEvents(printStream);
                printStream.println();
                EventQueue.this.auditTrail.dump(printStream);
            }
        }
    }

    private static class RunnableEvent
    extends ATIPEvent {
        static final int EVENT_ID = 10501;
        static final ATIPEventListener target = new RunnableTarget();
        final Runnable doRun;
        final Object lock;
        Exception exception;

        RunnableEvent(Runnable runnable, Object object) {
            super(target, 10501);
            this.doRun = runnable;
            this.lock = object;
        }
    }

    private static class RunnableTarget
    implements ATIPEventListener {
        RunnableTarget() {
        }

        public void processEvent(ATIPEvent aTIPEvent) {
            if (aTIPEvent instanceof RunnableEvent) {
                EventQueue.processRunnableEvent((RunnableEvent)aTIPEvent);
            }
        }
    }
}

