// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.info.app.tmc;

import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIFatalException;
import java.util.LinkedList;
import de.audi.atip.log.LogChannel;
import org.dsi.ifc.tmc.DSITmc;

public class PhonemeHandler
{
    private DSITmc dsi;
    private LogChannel logCh;
    private RequestQueue requestQueue;
    
    public PhonemeHandler(final LogChannel logCh) {
        this.logCh = logCh;
        this.requestQueue = new RequestQueue();
    }
    
    void setTmcDsi(final DSITmc dsi) {
        this.dsi = dsi;
    }
    
    Phoneme getPhoneme(final int n) {
        if (this.dsi == null) {
            this.logCh.log(10000000, 327964);
            return null;
        }
        final QueueElement queueElement = new QueueElement(n);
        this.requestQueue.queue(queueElement);
        return queueElement.waitForResponse();
    }
    
    void phonemesReceived(final Phoneme phoneme) {
        this.logCh.log(10000000, 327965, phoneme);
        this.requestQueue.dequeue(phoneme);
    }
    
    class RequestQueue
    {
        private LinkedList queue;
        
        RequestQueue() {
            this.queue = new LinkedList();
        }
        
        void queue(final QueueElement queueElement) {
            synchronized (this) {
                PhonemeHandler.this.logCh.log(10000000, 327966, queueElement.getMsgId());
                if (this.queue.isEmpty()) {
                    PhonemeHandler.this.logCh.log(10000000, 327967);
                    this.callDsi(queueElement.getMsgId());
                }
                this.queue.add(queueElement);
                PhonemeHandler.this.logCh.log(10000000, 327968, this.queue.size());
            }
        }
        
        private void callDsi(final int n) {
            try {
                PhonemeHandler.this.logCh.log(10000000, 327969, n);
                PhonemeHandler.this.dsi.phonemesForTmcMsg(n);
            }
            catch (final DSIFatalException ex) {
                PhonemeHandler.this.logCh.log(10000, 327970, ex);
            }
            catch (final DSINonFatalException ex2) {
                PhonemeHandler.this.logCh.log(10000, 327970, ex2);
            }
        }
        
        synchronized void dequeue(final Phoneme phoneme) {
            PhonemeHandler.this.logCh.log(10000000, 327971, phoneme, this.queue.size());
            QueueElement queueElement = (QueueElement)this.queue.removeFirst();
            queueElement.setPhoneme(phoneme);
            if (!this.queue.isEmpty()) {
                queueElement = (QueueElement)this.queue.getFirst();
                this.callDsi(queueElement.getMsgId());
            }
        }
    }
    
    class QueueElement
    {
        private static final long TIME = 300L;
        private int msgId;
        private boolean responseReceived;
        private Phoneme retrievedPhoneme;
        
        public QueueElement(final int msgId) {
            this.responseReceived = false;
            this.msgId = msgId;
        }
        
        int getMsgId() {
            return this.msgId;
        }
        
        synchronized Phoneme waitForResponse() {
            PhonemeHandler.this.logCh.log(10000000, 327972);
            while (!this.responseReceived) {
                try {
                    PhonemeHandler.this.logCh.log(10000000, 327973);
                    this.wait(300L);
                    if (!this.responseReceived) {
                        break;
                    }
                    continue;
                }
                catch (final InterruptedException ex) {
                    ex.printStackTrace();
                }
            }
            return new Phoneme(this.retrievedPhoneme.getRoadName(), this.retrievedPhoneme.getDirectionOfRoad1(), this.retrievedPhoneme.getDirectionOfRoad2(), this.retrievedPhoneme.getStartLocation(), this.retrievedPhoneme.getEndLocation());
        }
        
        synchronized void setPhoneme(final Phoneme retrievedPhoneme) {
            PhonemeHandler.this.logCh.log(10000000, 327974);
            this.retrievedPhoneme = retrievedPhoneme;
            this.responseReceived = true;
            this.notifyAll();
            PhonemeHandler.this.logCh.log(10000000, 327975);
        }
    }
}
