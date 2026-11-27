/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.smi;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.atip.log.LogChannelFactory;
import de.audi.atip.log.NullLogChannel;
import de.audi.tghu.smi.StateMachine;

class Logger {
    static final int SMI_SMM_SVC_ERROR = 10000;
    public static final int SMI_CRITICAL_ERROR = 1000;
    public static final int SMI_UNEXPECTED_ERROR = 1000;
    public static final int SMI_WARNING = 100000;
    public static final int SMI_INFO = 1000000;
    public static final int SM_INVALID_SMM = 1000;
    public static final int SM_INVALID_SSMM = 1000;
    public static final int SM_INVALID_ASMM = 10000;
    public static final int SM_DUPLICATE_SMM = 10000;
    public static final int SM_CRITICAL_MODEL_ERROR = 1000;
    public static final int SM_MODEL_ERROR = 10000;
    public static final int SM_POSSIBLE_MODEL_ERROR = 100000;
    public static final int SM_CRITICAL_INIT_ERROR = 1000000;
    public static final int SM_INIT_INFO = 1000000;
    public static final int SM_DETAILED_INIT_INFO = 100000000;
    public static final int SM_CRITICAL_QUEUE_ERROR = 1000;
    public static final int SM_CRITICAL_PROCESSING_ERROR = 1000;
    public static final int SM_PROCESSING_ERROR = 10000;
    public static final int SM_PROCESSING_PROBLEM = 1000000;
    public static final int SM_PROCESSING_INFO = 1000000;
    public static final int SM_EVENT_GENERATION = 10000000;
    public static final int SM_INCLUDE_STATE_BOUND = 10000000;
    public static final int SM_HISTORY_SET = 10000000;
    public static final int SM_HISTORY_RESTORATION = 10000000;
    public static final int SM_TRANSITION_TRIGGERING = 10000000;
    public static final int SM_TRANSITION_FIRING = 10000000;
    public static final int SM_GUARD_CHECK = 10000000;
    public static final int SM_STATE_ACTIVATION = 10000000;
    public static final int SM_MEDIATOR_ACTIVATION = 10000000;
    public static final int SM_ACTION_CALL = 10000000;
    public static final int SM_ACTION_CALL_ERROR = 10000;
    public static final int SM_SCREEN_ACTIVATION = 1000000;
    public static final int EVENT_TRACE = 1000000;
    public static final int EVENT_ROUTING = 10000000;
    public static final LogChannel DEFAULT_LOG_CHANNEL = new NullLogChannel();
    private LogChannelFactory logChFactory;
    private static final String LOG_CH_SMI = "Fw.SMI";
    private static final String LOG_CH_EVENT = "Fw.ATIPEvent";
    public LogChannel smi;
    public LogChannel[] sm = new LogChannel[4];
    public LogChannel event;

    Logger(LogChannelFactory logChannelFactory) {
        this.logChFactory = logChannelFactory;
        this.initLogChannels();
    }

    public Logger() {
        this.logChFactory = Framework.getLogChannelFactory();
        this.initLogChannels();
    }

    private void initLogChannels() {
        this.smi = this.logChFactory.getLogChannel(LOG_CH_SMI);
        for (int i = 0; i < 4; ++i) {
            this.sm[i] = DEFAULT_LOG_CHANNEL;
        }
        this.event = this.logChFactory.getLogChannel(LOG_CH_EVENT);
    }

    public void createLogChannel(StateMachine stateMachine) {
        int n = stateMachine.getTerminalID();
        this.sm[n] = this.logChFactory.getLogChannel("SM.sm-" + n + "-" + stateMachine.getTerminalName());
    }

    public void deleteLogChannel(StateMachine stateMachine) {
        int n = stateMachine.getTerminalID();
        this.logChFactory.deleteChannel("SM-" + n + "-" + stateMachine.getTerminalName());
        this.sm[n] = DEFAULT_LOG_CHANNEL;
    }
}

