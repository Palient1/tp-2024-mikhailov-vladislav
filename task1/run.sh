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

# Goes through directory and checks files' extensions. If there is a directory, then it calls itself in this directory. 
function copyDirectory () {
	if [ -f $1 ] && [ "$1" == "*.$extension" ]; then
		cp --backup=numbered --suffix='' $1 $backupFolder
	elif [ -d $1 ]; then
		for element in $1; do
			copyDirectory $1
		done
	fi
}

# Copies and archives
mkdir $backupFolder
copyDirectory "$file"
tar -zcf $backupArchiveName $backupFolder
echo 'done'

