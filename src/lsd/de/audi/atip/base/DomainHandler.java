/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.base;

import de.audi.atip.log.LogChannel;
import de.audi.atip.thread.ATIPThreadPool;
import java.io.ByteArrayOutputStream;
import java.io.OutputStream;
import java.io.PrintStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.startup.DSIStartup;
import org.dsi.ifc.startup.DSIStartupListener;

public class DomainHandler
implements DSIStartupListener {
    private static final long MAX_PREPARE_WAIT = Long.getLong((String)"startup.max.prepare.wait", (long)2000L).longValue();
    private static final long MAX_DOMAIN_WAIT = Long.getLong((String)"startup.max.domain.wait", (long)10000L).longValue();
    private static final Object domainSyncer = new Object();
    private static final int[] mapApp2Domain = new int[]{0, 2, 3, 4, 5, 6, 7, 8, 0, 9, 0, 10, 11};
    private int waitingForDomain = 0;
    private int nextToStart = 0;
    private DSIStartup dsi = null;
    private LogChannel log = null;
    private Domain[] domainState;

    public static int getDomainForApp(final int n) {
        if (n >= 0 && n < DomainHandler.mapApp2Domain.length) {
            return DomainHandler.mapApp2Domain[n];
        }
        return 0;
    }

    public DomainHandler(LogChannel logChannel) {
        this.log = logChannel;
        logChannel.log((int)1000000, (int)2031705, (Object)logChannel);
        this.domainState = new Domain[14];
        int n = 0;
        while (n < this.domainState.length) {
            this.domainState[n] = this.new Domain((int)n);
            ++n;
        }
    }

    Object getDomainSyncer() {
        return domainSyncer;
    }

    private int getNextToStart() {
        return this.nextToStart;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setNextToStart(final int nextToStart) {
        synchronized (DomainHandler.domainSyncer) {
            this.log.log(1000000, 2031706, nextToStart);
            this.nextToStart = nextToStart;
            this.log.log(100000, 2031707);
            DomainHandler.domainSyncer.notifyAll();
        }
    }

    public void initDSI(DSIStartup dSIStartup) {
        this.log.log((int)100000, (int)2031708, (Object)dSIStartup);
        this.dsi = dSIStartup;
    }

    public DSIStartup getDSI() {
        return this.dsi;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void prepareDomain(final int domain, final int status) {
        this.log.log((int)1000000, (int)2031709, (long)((long)domain), (long)((long)status));
        if (domain != 0) {
            Domain d = this.domainState[domain];
            synchronized (domainSyncer) {
                try {
                    if (d.startPrepare((int)status)) {
                        this.log.log((int)1000000, (int)2031710, (long)((long)domain), (long)((long)status));
                        if (this.dsi != null) {
                            this.dsi.startDomain((int)domain, (int)status);
                        } else {
                            ATIPThreadPool.getDefault().execute((Runnable)new Runnable(){

                                public void run() {
                                    try {
                                        Thread.sleep(4000L);
                                    }
                                    catch (InterruptedException interruptedException) {
                                        Thread.interrupted();
                                    }
                                    DomainHandler.this.startDomain(domain, status);
                                    try {
                                        Thread.sleep(20000L);
                                    }
                                    catch (InterruptedException interruptedException) {
                                        Thread.interrupted();
                                    }
                                    switch (domain) {
                                        case 9: {
                                            DomainHandler.this.updateDomainStatus_Audio(status, 1);
                                            break;
                                        }
                                        case 2: {
                                            DomainHandler.this.updateDomainStatus_Tuner(status, 1);
                                            break;
                                        }
                                        case 3: {
                                            DomainHandler.this.updateDomainStatus_Media(status, 1);
                                            break;
                                        }
                                        case 4: {
                                            DomainHandler.this.updateDomainStatus_Addressbook(status, 1);
                                            break;
                                        }
                                        case 5: {
                                            DomainHandler.this.updateDomainStatus_Phone(status, 1);
                                            break;
                                        }
                                        case 6: {
                                            DomainHandler.this.updateDomainStatus_Nav(status, 1);
                                            break;
                                        }
                                        case 7: {
                                            DomainHandler.this.updateDomainStatus_Info(status, 1);
                                            break;
                                        }
                                        case 8: {
                                            DomainHandler.this.updateDomainStatus_Car(status, 1);
                                            break;
                                        }
                                        case 11: {
                                            DomainHandler.this.updateDomainStatus_SWDL(status, 1);
                                            break;
                                        }
                                        case 10: {
                                            DomainHandler.this.updateDomainStatus_SDS(status, 1);
                                            break;
                                        }
                                        default:
                                    }
                                }
                            });
                        }
                    } else {
                        this.log.log((int)1000000, (int)2031711, (long)((long)domain), (long)((long)status));
                    }
                    if (this.waitingForDomain != 0) {
                        this.log.log((int)10000, (int)2031712, (long)((long)this.waitingForDomain));
                    }
                    this.waitingForDomain = domain;
                    if (d.waitForPrepareFinished()) {
                        this.log.log((int)1000000, (int)2031713, (long)((long)domain), (long)((long)status));
                    } else if (domain == this.getNextToStart()) {
                        this.log.log((int)10000, (int)2031714, (long)((long)domain), (long)((long)status));
                    } else {
                        this.log.log((int)100000, (int)2031715, (long)((long)domain), (long)((long)status));
                    }
                    this.waitingForDomain = 0;
                }
                catch (DSINonFatalException dSINonFatalException) {
                    this.log.log((int)10000, (int)2031716, (long)((long)domain), (long)((long)status), (Throwable)dSINonFatalException);
                    d.finishedPrepare((int)5);
                    return;
                }
                catch (DSIFatalException dSIFatalException) {
                    this.log.log((int)1000, (int)2031717, (Throwable)dSIFatalException);
                    d.finishedPrepare((int)5);
                    return;
                }
            }
        }
        else {
            this.log.log((int)100000, (int)2031718);
        }
    }

    public void waitForDomain(final int waitingForDomain, final int n) {
        this.log.log(100000, 2031719, waitingForDomain, n);
        if (waitingForDomain != 0) {
            if (this.waitingForDomain != 0) {
                this.log.log(10000, 2031712, this.waitingForDomain);
            }
            this.waitingForDomain = waitingForDomain;
            final int waitForState = this.domainState[waitingForDomain].waitForState(n);
            if (waitForState < n) {
                if (waitingForDomain == this.getNextToStart()) {
                    this.log.log(100000, 2031720, waitingForDomain, waitForState);
                }
                else {
                    this.log.log(100000, 2031721, waitingForDomain, waitForState);
                }
            }
            else if (waitForState > 5) {
                this.log.log(100000, 2031722, waitingForDomain, waitForState);
            }
            else {
                this.log.log(100000, 2031723, waitingForDomain, waitForState);
            }
            this.waitingForDomain = 0;
        }
        else {
            this.log.log(100000, 2031724);
        }
    }

    public void dumpDomainStartupTimes(final OutputStream outputStream, final String s) {
        final PrintStream printStream = new PrintStream(outputStream);
        printStream.print("Domain Startup Times:");
        for (int i = 0; i < this.domainState.length; ++i) {
            this.domainState[i].dumpState(printStream, s);
        }
        printStream.flush();
    }

    public String getDomainStartupTimerAsString() {
        ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        this.dumpDomainStartupTimes((OutputStream)byteArrayOutputStream, (String)"\n\t");
        return new String(byteArrayOutputStream.toByteArray());
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void startDomain(final int n, final int n2) {
        this.log.log(1000000, 2031725, n, n2);
        final Domain domain = this.domainState[n];
        synchronized (DomainHandler.domainSyncer) {
            domain.finishedPrepare(n2);
            DomainHandler.domainSyncer.notifyAll();
        }
    }

    public void updateDomainStatus_Addressbook(int n, int n2) {
        if (n2 == 1) {
            this.log.log((int)1000000, (int)2031726, (long)((long)n), (long)((long)n2));
            this.domainState[4].updateState((int)n);
        }
        else {
            this.log.log((int)1000000, (int)2031727, (long)((long)n), (long)((long)n2));
        }
    }

    public void updateDomainStatus_Audio(int n, int n2) {
        if (n2 == 1) {
            this.log.log((int)1000000, (int)2031728, (long)((long)n), (long)((long)n2));
            this.domainState[9].updateState((int)n);
        }
        else {
            this.log.log((int)1000000, (int)2031729, (long)((long)n), (long)((long)n2));
        }
    }

    public void updateDomainStatus_Car(int n, int n2) {
        if (n2 == 1) {
            this.log.log((int)1000000, (int)2031730, (long)((long)n), (long)((long)n2));
            this.domainState[8].updateState((int)n);
        }
        else {
            this.log.log((int)1000000, (int)2031731, (long)((long)n), (long)((long)n2));
        }
    }

    public void updateDomainStatus_EarlyApps(int n, int n2) {
        if (n2 == 1) {
            this.log.log((int)1000000, (int)2031732, (long)((long)n), (long)((long)n2));
            this.domainState[12].updateState((int)n);
        }
        else {
            this.log.log((int)1000000, (int)2031733, (long)((long)n), (long)((long)n2));
        }
    }

    public void updateDomainStatus_Info(int n, int n2) {
        if (n2 == 1) {
            this.log.log((int)1000000, (int)2031734, (long)((long)n), (long)((long)n2));
            this.domainState[7].updateState((int)n);
        }
        else {
            this.log.log((int)1000000, (int)2031735, (long)((long)n), (long)((long)n2));
        }
    }

    public void updateDomainStatus_PostStartup(int n, int n2) {
    }

    public void updateDomainStatus_Media(int n, int n2) {
        if (n2 == 1) {
            this.log.log((int)1000000, (int)2031736, (long)((long)n), (long)((long)n2));
            this.domainState[3].updateState((int)n);
        }
        else {
            this.log.log((int)1000000, (int)2031737, (long)((long)n), (long)((long)n2));
        }
    }

    public void updateDomainStatus_Nav(int n, int n2) {
        if (n2 == 1) {
            this.log.log((int)1000000, (int)2031738, (long)((long)n), (long)((long)n2));
            this.domainState[6].updateState((int)n);
        }
        else {
            this.log.log((int)1000000, (int)2031739, (long)((long)n), (long)((long)n2));
        }
    }

    public void updateDomainStatus_Phone(int n, int n2) {
        if (n2 == 1) {
            this.log.log((int)1000000, (int)2031740, (long)((long)n), (long)((long)n2));
            this.domainState[5].updateState((int)n);
        }
        else {
            this.log.log((int)1000000, (int)2031741, (long)((long)n), (long)((long)n2));
        }
    }

    public void updateDomainStatus_Root(int n, int n2) {
        if (n2 == 1) {
            this.log.log((int)1000000, (int)2031742, (long)((long)n), (long)((long)n2));
            this.domainState[1].updateState((int)n);
        }
        else {
            this.log.log((int)1000000, (int)2031743, (long)((long)n), (long)((long)n2));
        }
    }

    public void updateDomainStatus_SDS(int n, int n2) {
        if (n2 == 1) {
            this.log.log((int)1000000, (int)2031744, (long)((long)n), (long)((long)n2));
            this.domainState[10].updateState((int)n);
        }
        else {
            this.log.log((int)1000000, (int)2031745, (long)((long)n), (long)((long)n2));
        }
    }

    public void updateDomainStatus_SWDL(int n, int n2) {
        if (n2 == 1) {
            this.log.log((int)1000000, (int)2031746, (long)((long)n), (long)((long)n2));
            this.domainState[11].updateState((int)n);
        }
        else {
            this.log.log((int)1000000, (int)2031747, (long)((long)n), (long)((long)n2));
        }
    }

    public void updateDomainStatus_Tuner(int n, int n2) {
        if (n2 == 1) {
            this.log.log((int)1000000, (int)2031748, (long)((long)n), (long)((long)n2));
            this.domainState[2].updateState((int)n);
        }
        else {
            this.log.log((int)1000000, (int)2031749, (long)((long)n), (long)((long)n2));
        }
    }

    public void asyncException(int n, String string, int n2) {
        this.log.log((int)10000, (int)2031750, (Object)string, (long)((long)n), (long)((long)n2));
    }

    private class Domain {
        int id;
        int requested;
        int responded;
        int updated;
        long[] timeRequested = new long[6];
        long[] timeResponded = new long[6];
        long[] timeUpdated = new long[6];

        Domain(int n) {
            this.id = n;
            this.requested = 0;
            this.responded = 0;
            this.updated = 0;
        }

        boolean startPrepare(final int requested) {
            if (requested > this.requested) {
                this.requested = requested;
                if (this.timeRequested[requested] == 0L) {
                    this.timeRequested[requested] = System.currentTimeMillis();
                }
                return true;
            }
            return false;
        }

        void finishedPrepare(int n) {
            if (!(n <= this.responded)) {
                this.responded = n;
                if (this.timeResponded[n] == 0L) {
                    this.timeResponded[n] = System.currentTimeMillis();
                }
            }
        }

        boolean waitForPrepareFinished() {
            long l = System.currentTimeMillis() + MAX_PREPARE_WAIT;
            long l2 = MAX_PREPARE_WAIT + 1L;
            while (this.responded < this.requested && l2 > 0L && this.id == ((DomainHandler)DomainHandler.this).getNextToStart()) {
                try {
                    domainSyncer.wait((long)l2);
                }
                catch (InterruptedException interruptedException) {
                    Thread.interrupted();
                }
                l2 = l - System.currentTimeMillis() + 1L;
            }
            return !(this.responded < this.requested);
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        void updateState(final int updated) {
            synchronized (DomainHandler.domainSyncer) {
                this.updated = updated;
                if (this.timeUpdated[updated] == 0L) {
                    this.timeUpdated[updated] = System.currentTimeMillis();
                }
                DomainHandler.domainSyncer.notifyAll();
            }
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        int waitForState(final int n) {
            synchronized (DomainHandler.domainSyncer) {
                for (long n2 = System.currentTimeMillis() + DomainHandler.MAX_DOMAIN_WAIT, n3 = DomainHandler.MAX_DOMAIN_WAIT + 1L; this.updated < n && n3 > 0L && this.id == DomainHandler.this.getNextToStart(); n3 = n2 - System.currentTimeMillis() + 1L) {
                    try {
                        DomainHandler.domainSyncer.wait(n3);
                    }
                    catch (final InterruptedException ex) {
                        Thread.interrupted();
                    }
                }
                return this.updated;
            }
        }

        void dumpState(PrintStream printStream, String string) {
            printStream.print((String)string);
            printStream.print((String)"Domain: ");
            printStream.print((int)this.id);
            printStream.print((String)" ( state, requested, responded, updated )");
            int n = 2;
            while (n <= 5) {
                printStream.print((String)string);
                printStream.print((String)"(");
                printStream.print((int)n);
                printStream.print((String)",");
                printStream.print((long)this.timeRequested[n]);
                printStream.print((String)",");
                printStream.print((long)this.timeResponded[n]);
                printStream.print((String)",");
                printStream.print((long)this.timeUpdated[n]);
                printStream.print((String)")");
                ++n;
            }
        }
    }
}

