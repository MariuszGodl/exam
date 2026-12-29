#!bin/bash
grep "OK DOWNLOAD" cdlinux.ftp.log | cut -d '"' -f 2,4 | sort | uniq | cut -d '"' -f 2 | sed "s#.*/##" > result.txt
grep " 200 " cdlinux.www.log | cut -d '"' -f 2 | cut -d " " -f 2 | sed "s#.*/##" >> result.txt
cat result.txt | sort | uniq -c | sort | grep "\.iso" | cut-d '?' -f 1