#!/usr/bin/env bash

# Source this file to get bash completion for Parasoft C/C++test command line tools.
# You can also copy or sym-link this in /etc/bash_completions.d.

# You can also auto source this local to your user with the following steps:
# 1. Copy the following code fragment to ~/.bash_completion (Remove the comments):

# for bc in ~/.bash_completion.d/* ; do
#        [ -f "$bc" ] && . $bc
# done

# 2. Create the folder ~/.bash_completion.d
# 3. Copy this script (cpptest-completion.bash) over to ~/.bash_completion.d/
# 4. Start a new terminal and test to make sure it works
# 5. Done

shopt -s progcomp

find_install_dir()
{
    if [[ $install_dir == "" ]]
    then
        install_dir="$(dirname "$(command -v "${COMP_WORDS[0]}")")"
        if [[ $install_dir == */bin ]] 
        then
            install_dir=$(dirname "$install_dir")
        fi
    fi
}

find_compilers()
{
    find_install_dir
    local compilers
    compilers=$(find "$install_dir"/bin/engine/etc/compilers -type d -print0 | xargs -0 basename -a | tr '\n' ' ')
    mapfile -t COMPREPLY <<< "$(compgen -W "${compilers}" -- "$cur")"
}

find_configs()
{
    find_install_dir
    local configs

    configs=$(find "$install_dir"/configs/builtin/ -name "*.properties" -print0 | xargs -0 basename -a | sed 's/\(.*\)\.properties/\"builtin:\/\/\1\"/g')
    local IFS=$'\n'
    mapfile -t COMPREPLY <<< "$(compgen -W "${configs}" -- "$cur")"
}

_cpptestcli()
{
    local cur prev
    COMPREPLY=()

    cur=${COMP_WORDS[COMP_CWORD]}
    prev=${COMP_WORDS[COMP_CWORD-1]}

    if [[ "${prev}" == "-config" ]] ; then
        find_configs
    elif [[ "${cur}" == -* ]] ; then
        local args
        args+='-config -data -resource -dtp.autoconfig '
        args+='-include -exclude '
        args+='-bdf -gpj -import '
        args+='-fail -publish -report -settings -property '
        args+='-showdetails -appconsole -nobuild -version '
        args+='-list-configs -list-compilers -encodepass '
        args+='-machineid -help'
        mapfile -t COMPREPLY <<< "$(compgen -W "${args}" -- "$cur")"
    else
        _filedir
    fi
}

_cpptestcc()
{
    local cur prev
    COMPREPLY=()

    cur=${COMP_WORDS[COMP_CWORD]}
    prev=${COMP_WORDS[COMP_CWORD-1]}

    if [[ "${prev}" == "-compiler" ]] ; then
        find_compilers
    elif [[ "${prev}" == "-config" ]] ; then
        find_configs
    elif [[ "${cur}" == -* ]] ; then
        local args
        args+='-compiler -list-compilers '
        args+='-compiler -list-compilers '
        args+='-line-coverage -optimized-line-coverage '
        args+='-function-coverage -optimized-function-coverage '
        args+='-statement-coverage -optimized-statement-coverage '
        args+='-block-coverage -optimized-block-coverage '
        args+='-path-coverage '
        args+='-decision-coverage -optimized-decision-coverage '
        args+='-simple-condition-coverage -optimized-simple-condition-coverage '
        args+='-mcdc-coverage '
        args+='-call-coverage -optimized-call-coverage '
        args+='-include -exclude -ignore -workspace '
        args+='-coverage-data-variants -coverage-early-init -coverage-auto-finalization '
        args+='-optimized-coverage-corruption-detection -disable-auto-recovery-mode '
        args+='-template-coverage -psrc -techsupport '
        args+='-status -status-verbose '
        args+='-version -help -verbose'
        mapfile -t COMPREPLY <<< "$(compgen -W "${args}" -- "$cur")"
    else
        _filedir
    fi
}

_cpptesttrace()
{
    local cur
    COMPREPLY=()

    cur=${COMP_WORDS[COMP_CWORD]}
    if [[ "${cur}" == -* ]] ; then
        local args
        args+='--cpptesttraceOutputFile= --cpptesttraceTraceCommand= '
        args+='--cpptesttraceProjectName= --cpptesttraceCmdLinePrefix= '
        args+='--cpptesttraceEnvInOutput= --cpptesttraceEnvFile= '
        args+='--cpptesttraceEnvars= --cpptesttraceUseVariable= '
        args+='--cpptesttraceTraceLog= --cpptesttraceResponseFilePrefix= '
        args+='--cpptesttraceResponseFileOption= --cpptesttraceResponseFileParser= '
        args+='--cpptesttraceWorkingDir= --cpptesttraceHelp'
        mapfile -t COMPREPLY <<< "$(compgen -W "${args}" -- "$cur")"
    else
        _filedir
    fi
}

_cpptestscan()
{
    local cur
    COMPREPLY=()

    cur=${COMP_WORDS[COMP_CWORD]}
    if [[ "${cur}" == -* ]] ; then
        local args
        args+='--cpptestscanOutputFile= --cpptestscanProjectName= '
        args+='--cpptestscanRunOrigCmd= --cpptestscanCmdLinePrefix= '
        args+='--cpptestscanEnvInOutput= --cpptestscanEnvFile= '
        args+='--cpptestscanEnvars= --cpptestscanUseVariable= '
        args+='--cpptestscanResponseFilePrefix= --cpptestscanResponseFileOption= '
        args+='--cpptestscanResponseFileParser= --cpptestscanWorkingDir= '
        args+='--cpptestscanHelp'
        mapfile -t COMPREPLY <<< "$(compgen -W "${args}" -- "$cur")"
    else
        _filedir
    fi
}

complete -o filenames -F _cpptestcli cpptestcli
complete -o filenames -F _cpptestcc cpptestcc
complete -o filenames -F _cpptesttrace cpptesttrace
complete -o filenames -F _cpptestscan cpptestscan
