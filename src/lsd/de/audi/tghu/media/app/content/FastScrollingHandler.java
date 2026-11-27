/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.content;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.FastScrollingListener;
import de.audi.atip.hmi.modelaccess.ButtonModelApp;
import de.audi.atip.hmi.modelaccess.FastScrollingModelApp;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.media.app.ATIPServices;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaContent;

public class FastScrollingHandler {
    private static final long TITLE_TIME = 100L;
    private final Timer titleTimer;
    private final ModelListener modelListener = new ModelListener();
    private final TimerEventListener timerListener = new TimerEventListener();
    private final String id;
    private final int terminalID;
    private final Listener listener;
    private final MediaContent content;
    private final Logger logger;
    private final int triggerEvent;
    private final int returnEvent;
    private final FastScrollingModelApp entrySelector;
    private final LabelModelApp label;
    private final ButtonModelApp activationTrigger;
    private final ButtonModelApp returnTrigger;

    public FastScrollingHandler(int n, Listener listener, MediaContent mediaContent, Logger logger, int n2, int n3, FastScrollingModelApp fastScrollingModelApp, LabelModelApp labelModelApp, ButtonModelApp buttonModelApp, ButtonModelApp buttonModelApp2) {
        this.id = n == 1 ? "combi" : "main";
        this.terminalID = n;
        this.listener = listener;
        this.content = mediaContent;
        this.logger = logger;
        this.titleTimer = new Timer(this.id + "FSTitleTimer", 5, null, this.timerListener, 100L, true);
        this.triggerEvent = n2;
        this.returnEvent = n3;
        this.entrySelector = fastScrollingModelApp;
        this.label = labelModelApp;
        this.activationTrigger = buttonModelApp;
        this.returnTrigger = buttonModelApp2;
        this.initModels();
    }

    private void initModels() {
        this.entrySelector.setFastScrollingListener(this.modelListener);
        this.entrySelector.setLimits(1, 1, 1);
        this.entrySelector.setValue(1);
        this.activationTrigger.setButtonListener(this.modelListener);
        this.returnTrigger.setButtonListener(this.modelListener);
        this.label.setText("");
    }

    public void setEntries(int n) {
        int n2 = this.entrySelector.getValue();
        if (n2 > n) {
            this.entrySelector.setValue(n);
        }
        this.entrySelector.setLimits(1, n, 1);
    }

    public void setFocusedEntry(int n) {
        if (n < 0) {
            n = 0;
        }
        this.entrySelector.setValue(n + 1);
    }

    public void setLabel(int n, String string) {
        if (n + 1 == this.entrySelector.getValue()) {
            this.label.setText(string);
        }
    }

    private void triggerFastScrollingMode() {
        this.listener.fastScrollingTriggered(this);
        this.label.setText("");
        this.titleTimer.restart();
        this.logger.sm.log(1000000, 131580, (Object)this.content.getContentName(), (Object)this.id);
        ATIPServices.getHMIService().fireSMEvent(this.terminalID, this.triggerEvent);
    }

    private void returnFromFastScrollingMode() {
        this.titleTimer.cancel();
        this.listener.fastScrollingFinished(this, this.entrySelector.getValue() - 1);
        this.logger.sm.log(1000000, 131581, (Object)this.content.getContentName(), (Object)this.id);
        ATIPServices.getHMIService().fireSMEvent(this.terminalID, this.returnEvent);
    }

    private void updateSelection(int n) {
        if (n < 1) {
            n = 1;
        }
        if (n > this.entrySelector.getMaximum()) {
            n = this.entrySelector.getMaximum();
        }
        if (n != this.entrySelector.getValue()) {
            this.entrySelector.setValue(n);
            this.label.setText("");
            this.titleTimer.restart();
        }
        this.listener.selectionChanged(this, n - 1);
    }

    public static interface Listener {
        public void fastScrollingTriggered(FastScrollingHandler var1);

        public void fastScrollingFinished(FastScrollingHandler var1, int var2);

        public void selectionChanged(FastScrollingHandler var1, int var2);

        public void requestEntryLabel(FastScrollingHandler var1, int var2);
    }

    private class TimerEventListener
    implements TimerListener {
        private TimerEventListener() {
        }

        public void fireTimer(Timer timer) {
            if (timer == FastScrollingHandler.this.titleTimer) {
                ((FastScrollingHandler)FastScrollingHandler.this).logger.main.log(1000000, 131582, (Object)FastScrollingHandler.this.content.getContentName(), (Object)FastScrollingHandler.this.id);
                FastScrollingHandler.this.listener.requestEntryLabel(FastScrollingHandler.this, FastScrollingHandler.this.entrySelector.getValue() - 1);
            }
        }

        public void cancelTimer(Timer timer) {
        }
    }

    private class ModelListener
    implements ButtonListener,
    FastScrollingListener {
        private ModelListener() {
        }

        public void keyPressed(int n) {
        }

        public void keyTyped(int n) {
            if (n == FastScrollingHandler.this.activationTrigger.getID()) {
                ((FastScrollingHandler)FastScrollingHandler.this).logger.hmi.log(10000000, 131583, (Object)FastScrollingHandler.this.content.getContentName(), (Object)FastScrollingHandler.this.id);
                FastScrollingHandler.this.triggerFastScrollingMode();
            } else if (n == FastScrollingHandler.this.returnTrigger.getID()) {
                ((FastScrollingHandler)FastScrollingHandler.this).logger.hmi.log(10000000, 131584, (Object)FastScrollingHandler.this.content.getContentName(), (Object)FastScrollingHandler.this.id);
                FastScrollingHandler.this.returnFromFastScrollingMode();
            } else if (n == FastScrollingHandler.this.entrySelector.getID()) {
                ((FastScrollingHandler)FastScrollingHandler.this).logger.hmi.log(10000000, 131585, (Object)FastScrollingHandler.this.content.getContentName(), (Object)FastScrollingHandler.this.id);
                FastScrollingHandler.this.returnFromFastScrollingMode();
            } else {
                ((FastScrollingHandler)FastScrollingHandler.this).logger.hmi.log(100000, 131532, (Object)FastScrollingHandler.this.content.getContentName(), (long)n);
            }
        }

        public void keyReleased(int n) {
        }

        public void valueHit(int n, int n2) {
            if (n == FastScrollingHandler.this.entrySelector.getID()) {
                ((FastScrollingHandler)FastScrollingHandler.this).logger.hmi.log(10000000, 131586, (Object)FastScrollingHandler.this.content.getContentName(), (Object)FastScrollingHandler.this.id);
                FastScrollingHandler.this.updateSelection(n2);
            } else {
                ((FastScrollingHandler)FastScrollingHandler.this).logger.hmi.log(100000, 131532, (Object)FastScrollingHandler.this.content.getContentName(), (long)n);
            }
        }

        public void decrement(int n, int n2) {
            if (n == FastScrollingHandler.this.entrySelector.getID()) {
                ((FastScrollingHandler)FastScrollingHandler.this).logger.hmi.log(10000000, 131587, (Object)FastScrollingHandler.this.content.getContentName(), (Object)FastScrollingHandler.this.id);
                FastScrollingHandler.this.updateSelection(FastScrollingHandler.this.entrySelector.getValue() - n2);
            } else {
                ((FastScrollingHandler)FastScrollingHandler.this).logger.hmi.log(100000, 131532, (Object)FastScrollingHandler.this.content.getContentName(), (long)n);
            }
        }

        public void increment(int n, int n2) {
            if (n == FastScrollingHandler.this.entrySelector.getID()) {
                ((FastScrollingHandler)FastScrollingHandler.this).logger.hmi.log(10000000, 131588, (Object)FastScrollingHandler.this.content.getContentName(), (Object)FastScrollingHandler.this.id);
                FastScrollingHandler.this.updateSelection(FastScrollingHandler.this.entrySelector.getValue() + n2);
            } else {
                ((FastScrollingHandler)FastScrollingHandler.this).logger.hmi.log(100000, 131532, (Object)FastScrollingHandler.this.content.getContentName(), (long)n);
            }
        }
    }
}

