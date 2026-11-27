/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.development.model;

import de.audi.tghu.development.EngineeringException;
import de.audi.tghu.development.jobs.Job;
import de.audi.tghu.development.jobs.JobRunner;
import de.audi.tghu.development.model.ScreenElementModel;

public class RunnerModel
extends ScreenElementModel {
    private JobRunner jobRunner;
    private String statusLabel;

    public String getStatus() {
        return this.statusLabel;
    }

    public void setStatus(String string) {
        this.statusLabel = string;
    }

    public RunnerModel(JobRunner jobRunner) {
        super(11, 1);
        this.jobRunner = jobRunner;
        this.statusLabel = "status";
    }

    public boolean areRequiredFieldsSet() {
        return this.isLabelSet;
    }

    public void updateData(int n, long l, Object object) {
        if (n != this.namespace) {
            return;
        }
        this.widget.dataChanged();
    }

    public void performAction() throws EngineeringException {
        if (!this.isEditable()) {
            return;
        }
        Job job = this.jobRunner.createJob(this.getLabel());
        if (job != null) {
            this.jobRunner.asyncExec(job);
        }
    }
}

