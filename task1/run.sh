#!/bin/bash

# Gets variables
while [ -n "$1" ]; do
	case "$1" in
	--input_folder)
	        inputFolder="$2"
		;;
	--extension)
		extension="$2"
		;;
	--backup_folder)
		backupFolder="$2"
		;;
	--backup_archive_name)
		backupArchiveName="$2"		
		;;
	esac
	shift 2
done

# Copies and archives
mkdir $backupFolder
find $inputFolder -name /*.$extension -exec cp {} $backupFolder \;

cp -r $inputFolder/*.$extension $backupFolder
tar -zcvf $backupArchiveName $backupFolder
echo 'done'

