#!/bin/bash

cwd=$(cd $(dirname $0); pwd)
appdir=${cwd}/../

source ${cwd}/.env.sh

if [ "$1" == "-h" ]; then
	cat << EOS
# Usage
$ bin/test.sh [-l module_name] [-v] [--index n]
# Examples
$ bin/test.sh -l Reflection
$ bin/test.sh -v
$ bin/test.sh -index 0
EOS
	exit
fi

target=
if [ "$1" == "-l" ]; then
	shift
	peco_opt=
	if [ "${1}" != "" -a "${1:0:1}" != "-" ]; then
		peco_opt="--query ${1}"
		shift
	fi

	module=$(find tests/ -name 'test_*.py' | grep -v 'vendor' | peco ${peco_opt})
	if [ "${module}" == "" ]; then
		exit
	fi

	target=$(echo "$module" | sed -e 's/^.\///g')
	target=$(echo "$target" | sed -e 's/\//\./g')
	target=$(echo "$target" | sed -e 's/\.py$//g')
fi

# @see helper/environ.py
export PYJSON=1

while [ $# -gt 0 ]; do
	if [ "${1}" == "-v" ]; then
		export PYVERBOSE=1
	elif [ "${1}" == "--index" ]; then
		shift
		export TRANPTESTINDEX=$1
	fi
	shift
done

if [ "$target" == "" ]; then
	echo python -m unittest discover tests/
	cd ${appdir} && python -m unittest discover tests/ -t .
else
	echo python -m unittest ${target}
	cd ${appdir} && python -m unittest ${target}
fi
