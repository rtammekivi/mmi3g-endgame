/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.development.jobs;

import de.audi.tghu.development.jobs.JobConfigurationException;
import de.audi.tghu.development.jobs.JobRunner;

public abstract class Job {
    public static final int MSG_ERR = 0;
    public static final int MSG_WARN = 1;
    public static final int MSG_INFO = 2;
    public static final int MSG_VERBOSE = 3;
    public static final int MSG_DEBUG = 4;
    private JobRunner runner;
    private String jobName;
    private boolean invalid;

    public void setJobName(String string) {
        this.jobName = string;
    }

    public String getJobName() {
        return this.jobName;
    }

    public void log(String string) {
        this.log((String)string, (int)2);
    }

    public void log(String string, int n) {
        this.getRunner().log((Job)this, (String)string, (int)n);
    }

    protected void setRunner(JobRunner jobRunner) {
        this.runner = jobRunner;
    }

    protected JobRunner getRunner() {
        return this.runner;
    }

    public void execute() throws Exception {
    }

    final void perform() {
        Throwable throwable;
        if (!this.invalid) {
            this.getRunner().fireJobStarted((Job)this);
            throwable = null;
            try {
                this.execute();
            }
            catch (Exception exception) {
                throwable = exception;
            }
            catch (Error error) {
                throwable = error;
            }
            finally {
                this.getRunner().fireJobFinished((Job)this, (Throwable)throwable);
            }
        } else {
            try {
                this.log((String)"Trying to execute invalidated job, skip execution", (int)1);
            }
            finally {
                this.getRunner().fireJobFinished((Job)this, (Throwable)new JobConfigurationException((String)("Invalideted Job: " + this.getJobName())));
            }
        }
    }

    final void markInvalid() {
        this.invalid = true;
    }

    protected final boolean isInvalid() {
        return this.invalid;
    }
}

