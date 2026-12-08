sd=$1
n=1
while [ -d $sd/logs/$n ]; do
    n=$((n + 1))
done
d=$sd/logs/$n
mkdir -p $d
cp /fs/tmpfs/*.txt $d/
cat /etc/version/ifs-root-version.txt > $d/version.txt
date > $d/date.txt
ls -l /HBpersistence > $d/hbpersistence.txt
sloginfo > $d/slog.txt 2>&1
pidin > $d/pidin.txt 2>&1
echo done > $d/done.txt
