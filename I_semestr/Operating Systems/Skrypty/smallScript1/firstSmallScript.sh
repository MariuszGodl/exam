grep "OK DOWNLOAD" cdlinux.ftp.log | cut -d '"' -f 2,4 | sort |
uniq | cut -d '"' -f 2 | sed "s/.*\///" > final.txt

grep " 200 " -a cdlinux.www.log | cut -d ":" -f 2- |
sed "s/ .* \// /" | sed "s/ HTTP.*//" | sort | uniq | cut -d " " -f 2 |
sed "s/.*\///" | grep -a "cdl" | sed "s/.*cdl/cdl/" >> final.txt

cat final.txt | sort | uniq -c 
