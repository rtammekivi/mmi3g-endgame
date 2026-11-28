COMPONENTS += a2dp-config
a2dp-config.out := mme_data.sql
FW_EXTRA += ifs:mnt/ifs-root/usr/bin/PSSBSSProcess.sh=$O/a2dp-config/PSSBSSProcess.sh \
            efs:mme/db/mme_data.sql=$O/a2dp-config/mme_data.sql \
            efs:lsd/lsd.sh=$O/a2dp-config/lsd.sh \
            efs+:etc/pss.cfg=$O/a2dp-config/pss.cfg \
            ifs:mnt/ifs-root/etc/version/ifs-root-version.txt=$O/a2dp-config/ifs-root-version.txt \
            efs:etc/version/efs-system-version.txt=$O/a2dp-config/efs-system-version.txt \
            efs:etc/version/MainUnit-version.txt=$O/a2dp-config/MainUnit-version.txt
a2dp-config.deps := version.txt
$(addprefix $O/a2dp-config/,PSSBSSProcess.sh pss.cfg lsd.sh ifs-root-version.txt efs-system-version.txt MainUnit-version.txt): $O/a2dp-config/mme_data.sql ;
