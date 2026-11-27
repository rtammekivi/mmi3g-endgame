// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.development.model;

import de.audi.tghu.development.jobs.JobEvent;
import de.audi.tghu.development.EngineeringException;
import java.util.Enumeration;
import de.audi.tghu.development.jobs.JobRunner;
import de.audi.tghu.development.manager.LogMan;
import de.audi.tghu.development.renderer.ScreenRenderer;
import de.audi.tghu.development.renderer.JobScreen;
import java.util.Hashtable;
import de.audi.tghu.development.jobs.JobListener;

public class JobModel extends ScreenElementModel implements JobListener
{
    private Hashtable jobList;
    
    public JobModel() {
        super(10, 1);
        this.jobList = new Hashtable(20);
    }
    
    public boolean areRequiredFieldsSet() {
        return super.isLabelSet;
    }
    
    public void updateData(final int n, final long n2, final Object o) {
        if (n != super.namespace) {
            return;
        }
        super.widget.dataChanged();
    }
    
    public void performAction() throws EngineeringException {
        if (!this.isEditable()) {
            return;
        }
        this.jobList.clear();
        final JobRunner jobRunner = JobScreen.getJobRunner();
        Enumeration keys;
        if (jobRunner != null && jobRunner.scan("/mnt", "sdcard*/jobs/job.mf", "job.mf")) {
            keys = jobRunner.getJobDefinitions().keys();
            while (keys.hasMoreElements()) {
                final String label = (String)keys.nextElement();
                final RunnerModel runnerModel = new RunnerModel(jobRunner);
                runnerModel.setLabel(label);
                this.jobList.put(label, runnerModel);
            }
            RunnerModel[] array;
            if (this.jobList.size() > 0) {
                array = (RunnerModel[])(Object)this.jobList.values().toArray(new RunnerModel[this.jobList.size()]);
                try {
                    ScreenRenderer.getInstance().enterJobScreen(this, array);
                }
                catch (final Exception ex) {
                    ex.printStackTrace();
                }
            }
            else {
                ScreenRenderer.getInstance().createErrorScreen("No jobs found!", null);
            }
        }
        else {
            LogMan.log("no jobs found");
        }
    }
    
    private RunnerModel getRunnerByJobName(final JobEvent jobEvent) {
        RunnerModel runnerModel = null;
        final String jobName = jobEvent.getJob().getJobName();
        if (jobName == null) {
            LogMan.log("@getRunnerByJobName -> jobName is null");
        }
        else {
            runnerModel = (RunnerModel)this.jobList.get(jobName);
            if (runnerModel == null) {
                LogMan.log("Job not found: " + jobName);
            }
        }
        return runnerModel;
    }
    
    public void jobFinished(final JobEvent jobEvent) {
        final RunnerModel runnerByJobName = this.getRunnerByJobName(jobEvent);
        if (runnerByJobName != null) {
            if (jobEvent.getException() == null) {
                runnerByJobName.setStatus("done");
            }
            else {
                runnerByJobName.setStatus("failed");
            }
        }
    }
    
    public void jobStarted(final JobEvent jobEvent) {
        if (jobEvent == null) {
            LogMan.log("@jobStarted -> JobEvent is null");
        }
        final RunnerModel runnerByJobName = this.getRunnerByJobName(jobEvent);
        if (runnerByJobName != null) {
            runnerByJobName.setStatus("running");
        }
    }
    
    public void messageLogged(final JobEvent jobEvent) {
    }
}
