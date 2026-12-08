#!/usr/bin/env bash

[ -z "$_ZFS_UTILS_SH" ] && _ZFS_UTILS_SH=on || return 0

# set -Eeuo pipefail
# shopt -s inherit_errexit 2>/dev/null || true

zut::listAllDSs(){
    zfs get ${2:-encryption} -${4:-""}Ht ${3:-filesystem} -o name,value $1
}
zut::listByType(){
    zut::listAllDSs $1 origin $2 $3
}
zut::getProp(){
    zut::listAllDSs $1 $2 $3 $4 | awk '{print $2}'
}
zut::listAllDSnCl(){
    zut::listByType $1 filesystem r
}
zut::listNonCloneDS(){
    zut::listAllDSnCl $1 | awk '{if($2 == "-"){print $1}}'
}
zut::listCloneDS(){
    zut::listAllDSnCl $1 | awk '{if($2 != "-"){print $1}}'
}
zut::listAllSnaps(){
    zut::listByType $1 snapshot | awk '{print $1}'
}
zut::firstSnap(){
    zut::listAllSnaps $1 | head -${2:-1}
}
zut::lastSnap(){
    zut::listAllSnaps $1 | tail -${2:-1}
}
zut::exists(){
    [ -n "$1" ] && zfs list -Ho name $1 2>/dev/null | grep -q "$1" || return 1
}
zut::poolName(){
    if echo $1 | grep -q "/"; then
        echo $1 | cut -d/ -f1
    elif echo $1 | grep -q "@"; then
        echo $1 | cut -d@ -f1
    elif echo $1 | grep -q "#"; then
        echo $1 | cut -d'#' -f1
    else
        echo $1
    fi
}
zut::getHold(){
    zfs holds $1 -H
}
zut::setHold(){
    zut::hasHold $1 $2 || zfs hold ${3:-''} $2 $1
}
zut::hasHold(){
    local _tg=${2:-$1}
    if [ "$_tg" = "$1" ]; then
        zut::getHold $1 | grep -q "$1"
    else
        zut::getHold $1 | awk "{if(\$2 == \"$_tg\"){print \$0}}" | grep -q "$1"
    fi
}
zut::release(){
    zut::hasHold $1 $2 && zfs release ${3:-''} $2 $1
}
zut::listNoHoldSnaps(){
    for _snp in $(zut::listAllSnaps $1 ); do
        if ! zut::hasHold $_snp ; then
            echo $_snp
        fi
    done
}
zut::getRootDS(){
    mount | awk '{if($3 == "/" && $5 == "zfs"){print $1}}'
}
zut::getRootPool(){
    zut::getRootDS | cut -d/ -f1
}
zut::getClone(){
    _zp=$(zut::poolName $1 )
    zut::listAllDSs $_zp origin filesystem r | awk "{if(\$2 == \"$1\"){print \$1}}"
}
zut::hasClone(){
    [ -n "$(zut::getClone $1 )" ]
}
zut::findSudoer(){
    for i in /home/*; do
        _nm=$(basename $i )
        [ "$(id -u $_nm )" = "1000" ] && echo $_nm && break
    done
}
zut::createDS(){
    if ! zut::exists $1; then
        zfs create $2 $1
    fi
}
