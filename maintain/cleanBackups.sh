#!/bin/bash

_td=$(date +%j )
_fl=bin/cleanBackup.conf
. zfs-utils.sh
helptxt(){
    cat << EOH
    $0 [options] DATASET

    Checks all snapshots age on DATASET and according to a config file 'bin/cleanBackup.conf'
    adds 'recent', 'XX-DATASET_NAME' holds and releases all but the n-th configured snapshot hold

    Options
        -h/--help print this message

    Arguments
        DATASET top level dataset to be prepared for clean

    Example
        $0 backup-pool/my-machine
EOH
}
set -x

getHold(){
    zut::getHold $1 $2 | awk '{print $2}'
}
setHolds(){
    for _snp in $(zut::listAllSnaps $1); do
        _dt=$(echo $_snp | cut -d@ -f2 )
        _dff=$(($_td-$(date -d $_dt +%j )))
        _hld=$(echo $_snp | cut -d@ -f1 )
        _lhd=
        _tgg=found
        for _mx in $(grep -v '^#' $_fl | awk "{if(\$1 == \"$_hld\"){print \$2}}"); do
            if [ $_dff -ge $_mx ]; then
                zut::setHold $_snp ${_mx}_$_hld -r
                [ -n "$_ldl" ] && zut::release $_snp $_lhl -r
                _tgg=
                break
            elif [ $_dff -lt $_mx ]; then
                _tmp=${_mx}_$_hld
                [ -z "$_ldl" ] && zut::hasHold $_snp $_tmp && _ldl=$_tmp

            fi
        done
        [ -n "$_tgg" ] && zut::setHold $_snp recent -r
    done
}
setSnapHold(){
    local _tsn=$(eval "$2 $1")
    [ -z "$_tsn" ] && return 0
    _hld=$(echo $2 | cut -dS -f1 | sed "s|zut::||g")
    zut::setHold $_tsn $_hld -r
}
setFirst(){
    setSnapHold $1 zut::firstSnap
}
setLast(){
    lastHold.sh $1 1 last
}
printMtch(){
    _frst=$(echo $1 | cut -d_ -f1 )
    _scnd=$(echo $1 | cut -d_ -f2 )
    grep -v '^#' $_fl | awk "{if(\$2 == \"$_frst\" && \$1 == \"$_scnd\"){print \$3}}"
}
mergeDiffs(){
    _str=
    for i in $(grep -v '^#' $_fl | awk '{print $2}' | sort | uniq ); do
        [ -z "$_str" ] && _str=$i || _str="$_str\|$i"
    done
    echo $_str
}
getHoldDayDiff(){
    _ts=$(LC_ALL=C getHold $1 | awk "{if(\$2 == \"$2\"){print \$4,\$5,\$6,\$7}}")
    _dyt=$(date +%j); _dyh=$(date -d "$_ts" +%j)
    if [ $_dyt -ge $_dyh ]; then
        echo $(($_dyt-$_dyh))
    else
        _lst=$(date -d "$(($(date +%Y)-1))-12-31" +%j)
        echo $(($_lst+$_dyt-$_dyh))
    fi
}
removeHolds(){
    _frst=1
    _mtch=$(mergeDiffs)
    for _snp in $(zut::listAllSnaps $1); do
        zut::hasHold $_snp first && continue
        zut::hasHold $_snp 'last' && break
        _hld=$(getHold $_snp | grep "\($_mtch\)")
        [ -z "$_hld" ] && continue
        _dff=$(getHoldDayDiff $_snp $_hld )
        [ -z "$_hld" ] && break
        _fct=$(printMtch $_hld)
        if [ $((${_frst}%${_fct})) -ne 0 ] && [ $_dff -eq 0 ]; then
            zut::release $_snp $_hld -r
        fi
        _frst=$(($_frst+1))
    done
}

main(){
    case "$1" in
    
    -h|--help)
        helpTxt
        return 0
        ;;
    esac
    setFirst $1
    setLast $1
    setHolds $1
    removeHolds $1
}

main $1
