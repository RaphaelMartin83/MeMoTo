#!/bin/bash

# The version is read from the environment variable MMT_TAG, for instance v1.2.3 or refs/tags/v1.2.3
# Other references (branches, pull requests) have no version
getVersionFromTag()
{
    printenv MMT_TAG | sed -nE 's#^(refs/tags/)?v([0-9].*)$#\2#p'
}

# $1 is the position of the number in the version, starting from 1
# Displays 0 when there is no such number
getVersionNumberFromTag()
{
    local version_number=$(getVersionFromTag | awk -F . -v position="$1" '{print $position}' | sed -E 's/[^0-9].*$//')
    echo "${version_number:-0}"
}

getVersionMajorFromTag()
{
    getVersionNumberFromTag 1
}

getVersionMinorFromTag()
{
    getVersionNumberFromTag 2
}

getVersionPatchFromTag()
{
    getVersionNumberFromTag 3
}
