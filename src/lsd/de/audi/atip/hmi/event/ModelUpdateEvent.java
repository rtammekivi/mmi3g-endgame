/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.event;

import de.audi.atip.hmi.event.ATIPEvent;
import de.audi.atip.hmi.event.ATIPEventListener;

public class ModelUpdateEvent
extends ATIPEvent {
    public static final int MODELUPDATE_FIRST = 10301;
    public static final int MODELUPDATED = 10301;
    public static final int MODELUPDATE_LAST = 10301;
    public static final int BUTTON_MODEL = 1;
    public static final int CHOICE_MODEL = 2;
    public static final int LABEL_MODEL = 3;
    public static final int LIST_MODEL = 4;
    public static final int RANGE_MODEL = 5;
    public static final int SPELLER_MODEL = 6;
    public static final int MATCH_SPELLER_MODEL = 7;
    public static final int TEXTFIELD_MODEL = 8;
    public static final int METRIC_MODEL = 9;
    public static final int SLIDING_LIST_MODEL = 10;
    public static final int DATA_MODEL = 11;
    public static final int DYNAMIC_LIST_MODEL = 12;
    public static final int TOOLTIP_LIST_MODEL = 13;
    public static final int FAST_SCROLLING_MODEL = 14;
    public static final int SPELLER_MODEL_ASIA = 15;
    public static final int MODEL_GROUP = 100;
    public static final int VALUE_UPDATED = 1;
    public static final int STATUS_CHANGED = 2;
    public static final int NOTIFICATION_CHANGED = 3;
    public static final int LIMITS_CHANGED = 4;
    public static final int DIMENSION_CHANGED = 5;
    public static final int CONTENT_CHANGED = 6;
    public static final int ROW_ADDED = 7;
    public static final int ROW_CHANGED = 8;
    public static final int ROW_REMOVED = 9;
    public static final int CELL_CHANGED = 10;
    public static final int VALID_CHARS_CHANGED = 11;
    public static final int NEW_DATA_AVAILABLE = 12;
    public static final int FORMAT_CHANGED = 13;
    public static final int DEFERRED_CONNECTED = 14;
    public static final int SLIDINGLIST_FILLED_FROM_START = 15;
    public static final int TRANSACTION_FINISHED = 16;
    private int modelId;
    private int modelType;
    private int updateType;
    private int clientData1;
    private int clientData2;
    private int hints;
    private ModelUpdateEvent[] nestedEvents = null;

    public ModelUpdateEvent(ATIPEventListener aTIPEventListener, int n) {
        super(aTIPEventListener, n);
    }

    public ModelUpdateEvent(ATIPEventListener aTIPEventListener, int n, int n2, int n3, int n4, int n5, int n6) {
        super(aTIPEventListener, n);
        this.modelId = n3;
        this.updateType = n4;
        this.modelType = n2;
        this.clientData1 = n5;
        this.clientData2 = n6;
    }

    public int getModelId() {
        return this.modelId;
    }

    public void setModelId(int n) {
        this.modelId = n;
    }

    public int getModelType() {
        return this.modelType;
    }

    public void setModelType(int n) {
        this.modelType = n;
    }

    public int getUpdateType() {
        return this.updateType;
    }

    public void setUpdateType(int n) {
        this.updateType = n;
    }

    public int getClientData1() {
        return this.clientData1;
    }

    public void setClientData1(int n) {
        this.clientData1 = n;
    }

    public int getClientData2() {
        return this.clientData2;
    }

    public void setClientData2(int n) {
        this.clientData2 = n;
    }

    public int getHints() {
        return this.hints;
    }

    public void setHints(int n) {
        this.hints = n;
    }

    public void setNestedEvents(ModelUpdateEvent[] modelUpdateEventArray) {
        this.nestedEvents = modelUpdateEventArray;
    }

    public ModelUpdateEvent[] getNestedEvents() {
        return this.nestedEvents;
    }

    String modelType2Text() {
        switch (this.getModelType()) {
            case 1: {
                return "BUTTON_MODEL";
            }
            case 2: {
                return "CHOICE_MODEL";
            }
            case 3: {
                return "LABEL_MODEL";
            }
            case 4: {
                return "LIST_MODEL";
            }
            case 5: {
                return "RANGE_MODEL";
            }
            case 6: {
                return "SPELLER_MODEL";
            }
            case 7: {
                return "MATCH_SPELLER_MODEL";
            }
            case 8: {
                return "TEXTFIELD_MODEL";
            }
            case 9: {
                return "METRIC_MODEL";
            }
            case 10: {
                return "SLIDING_LIST_MODEL";
            }
            case 11: {
                return "DATA_MODEL";
            }
            case 12: {
                return "DYNAMIC_LIST_MODEL";
            }
            case 13: {
                return "TOOLTIP_LIST_MODEL";
            }
            case 100: {
                return "MODEL_GROUP";
            }
        }
        return "<UNKNOWN>";
    }

    String updateType2Text() {
        switch (this.getUpdateType()) {
            case 1: {
                return "VALUE_UPDATED";
            }
            case 2: {
                return "STATUS_CHANGED";
            }
            case 3: {
                return "NOTIFICATION_CHANGED";
            }
            case 4: {
                return "LIMITS_CHANGED";
            }
            case 5: {
                return "DIMENSION_CHANGED";
            }
            case 6: {
                return "CONTENT_CHANGED";
            }
            case 7: {
                return "ROW_ADDED";
            }
            case 8: {
                return "ROW_CHANGED";
            }
            case 9: {
                return "ROW_REMOVED";
            }
            case 10: {
                return "CELL_CHANGED";
            }
            case 11: {
                return "VALID_CHARS_CHANGED";
            }
            case 12: {
                return "NEW_DATA_AVAILABLE";
            }
            case 13: {
                return "FORMAT_CHANGED";
            }
            case 14: {
                return "DEFERRED_CONNECTED";
            }
            case 15: {
                return "SLIDINGLIST_FILLED_FROM_START";
            }
            case 16: {
                return "TRANSACTION_FINISHED";
            }
        }
        return "<UNKNOWN>";
    }

    public String toString() {
        return "de.audi.atip.hmi.event.ModelUpdateEvent: [" + this.getPosted() + "] modelId = " + this.getModelId() + " modelType = " + this.modelType2Text() + " (" + this.getModelType() + ") updateType = " + this.updateType2Text() + " (" + this.getUpdateType() + ")";
    }
}

