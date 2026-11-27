/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.development.jobs;

import de.audi.tghu.development.jobs.IJobLogger;
import de.audi.tghu.development.jobs.Job;
import de.audi.tghu.development.jobs.JobClassLoader;
import de.audi.tghu.development.jobs.JobConfigurationException;
import de.audi.tghu.development.jobs.JobDefinition;
import de.audi.tghu.development.jobs.JobListener;
import de.audi.tghu.development.jobs.JobRunner;
import de.audi.tghu.development.util.DirectoryScanner;
import de.audi.tghu.development.util.IErrorTypeDelegate;
import java.io.File;
import java.io.FileInputStream;
import java.io.IOException;
import java.io.InputStream;
import java.util.Enumeration;
import java.util.Iterator;
import java.util.Properties;

public class JobManifestScanJob
extends Job {
    static final String JOB_NAME = "jobScan";
    private static final String PROP_CLASSPATH = "classpath";
    private static final String PROP_PREFIX_JOB = "job.";
    private static final String PROP_OPTION_LOGGER = "__option.logger";
    private String dir;
    private String pattern;
    private String name;
    private File manifest;

    public void setScanDir(String string) {
        this.dir = string;
    }

    public void setSearchPattern(String string) {
        this.pattern = string;
    }

    public void setManifestName(String string) {
        this.name = string;
    }

    public File getManifestFile() {
        return this.manifest;
    }

    public void execute() throws Exception {
        this.manifest = null;
        DirectoryScanner directoryScanner = new DirectoryScanner(JobRunner.ERROR_DELEGATOR);
        directoryScanner.setBasedir(this.dir);
        directoryScanner.setIncludes(new String[]{this.pattern});
        String string = "Scanning " + this.dir + "/" + this.pattern + " for Jobmanifest '" + this.name + "'";
        this.log(string, 3);
        directoryScanner.scan();
        if (directoryScanner.getIncludedFilesCount() > 0) {
            File file = new File(directoryScanner.getBasedir(), directoryScanner.getIncludedFiles()[0]);
            String string2 = file.getAbsolutePath();
            string2 = string2.substring(0, string2.length() - this.name.length());
            this.parseManifest(string2, file);
            this.manifest = file;
        }
    }

    private void parseManifest(String string, File file) throws JobConfigurationException {
        this.log((String)("Parsing Jobmanifest: " + file), (int)3);
        Properties properties = new Properties();
        FileInputStream fileInputStream = null;
        try {
            fileInputStream = new FileInputStream((File)file);
            properties.load((InputStream)fileInputStream);
        }
        catch (IOException iOException) {
            throw new JobConfigurationException((String)("Unable to parse " + file.getAbsolutePath()), (Throwable)iOException);
        }
        finally {
            if (fileInputStream != null) {
                try {
                    ((InputStream)fileInputStream).close();
                }
                catch (Exception exception) {}
            }
        }
        this.handleLoggerOptions((String)properties.getProperty((String)PROP_OPTION_LOGGER));
        JobRunner jobRunner = this.getRunner();
        jobRunner.setBasedir((String)string);
        ClassLoader classLoader = de.audi.tghu.development.jobs.JobRunner.class.getClassLoader();
        String string2 = properties.getProperty((String)PROP_CLASSPATH);
        if (string2 != null) {
            String string5 = string2.trim();
            classLoader = new JobClassLoader((ClassLoader)classLoader, (JobRunner)jobRunner, (String)string5);
        }
        Enumeration enumeration = properties.propertyNames();
        while (enumeration.hasMoreElements()) {
            String string3 = (String)enumeration.nextElement();
            String string4 = properties.getProperty((String)string3);
            if (string3.startsWith((String)PROP_PREFIX_JOB) && string3.length() > 4) {
                string3 = string3.substring((int)4);
                JobDefinition jobDefinition = new JobDefinition();
                jobDefinition.setName((String)string3);
                jobDefinition.setClassName((String)string4);
                jobDefinition.setClassLoader((ClassLoader)classLoader);
                Class clazz = jobDefinition.getJobClass((JobRunner)jobRunner);
                if (clazz != null) {
                    jobRunner.addJobDefinition((String)string3, (Class)clazz);
                    continue;
                }
                this.log((String)("Job definition skipped: " + string3 + " (" + jobDefinition.getClassName() + ") - failure during processing"), (int)3);
                continue;
            }
            jobRunner.setUserProperty((String)string3, (String)string4);
        }
    }

    private void handleLoggerOptions(String trim) {
        if (trim == null || trim.length() == 0) {
            return;
        }
        boolean emacsMode = false;
        int messageOutputLevel = 2;
        trim = trim.trim();
        final char[] charArray = trim.toCharArray();
        for (int i = 0; i < charArray.length; ++i) {
            switch (charArray[i]) {
                case 'e': {
                    emacsMode = true;
                    break;
                }
                case '0': {
                    messageOutputLevel = 0;
                    break;
                }
                case '1': {
                    messageOutputLevel = 1;
                    break;
                }
                case '2': {
                    messageOutputLevel = 2;
                    break;
                }
                case '3': {
                    messageOutputLevel = 3;
                    break;
                }
                case '4': {
                    messageOutputLevel = 4;
                    break;
                }
                default:
            }
        }
        final JobRunner runner = this.getRunner();
        if (runner != null) {
            final Iterator iterator = runner.getJobListeners().iterator();
            JobListener jobListener;
            while (iterator.hasNext()) {
                jobListener = (JobListener)iterator.next();
                if (jobListener instanceof IJobLogger) {
                    final IJobLogger jobLogger = (IJobLogger)jobListener;
                    jobLogger.setEmacsMode(emacsMode);
                    jobLogger.setMessageOutputLevel(messageOutputLevel);
                }
            }
        }
    }

}

