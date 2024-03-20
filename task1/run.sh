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
	for element in "$1"/*; do
		if [[ -f "$element" && "$element" == *".$extension" ]]; then
			echo 123
			cp --backup=numbered --suffix='' $element $backupFolder
		elif [ -d $element ]; then
			copyDirectory $element
		fi
	done
}

# Copies and archives
mkdir $backupFolder
copyDirectory $inputFolder
tar -zcf $backupArchiveName $backupFolder
echo 'done'

