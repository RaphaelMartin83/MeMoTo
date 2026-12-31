#!/bin/bash

set -e

source /var/mmt/toolchains/common.sh

# Extract version from tag
MMT_VERSION_FULL=$(getVersionFromTag)
MMT_VERSION_MAJOR=$(getVersionMajorFromTag)
MMT_VERSION_MINOR=$(getVersionMinorFromTag)
MMT_VERSION_PATCH=$(getVersionPatchFromTag)

# Repo is expected to be mapped in /var/mmt

buildDir="/tmp/buildmmt"
deployDir="/tmp/deploymmt"
archive="$deployDir/MeMoTo-macos.zip"

# Compiles for Intel (x86_64) and Apple (aarch64) processors
for arch in x86_64 aarch64
do
  BUILD_ARCH="$arch" qt-cmake \
    -DMEMOTO_VERSION_MAJOR="${MMT_VERSION_MAJOR}" \
    -DMEMOTO_VERSION_MINOR="${MMT_VERSION_MINOR}" \
    -DMEMOTO_VERSION_PATCH="${MMT_VERSION_PATCH}" \
    -DMEMOTO_VERSION_FULL="${MMT_VERSION_FULL}" \
    -DCMAKE_BUILD_TYPE=Release \
    -S /var/mmt/MMT/ \
    -B "$buildDir/$arch" \
    -G Ninja
  # The tests can't run on linux, so only the application is compiled
  cmake --build "$buildDir/$arch" --target MMT
done

# Gathers both in a single application which runs on all the Macs
rm -rf "$deployDir"
mkdir -p "$deployDir"
cp -R "$buildDir/x86_64/MMT.app" "$deployDir"
lipo -create \
  "$buildDir/x86_64/MMT.app/Contents/MacOS/MMT" \
  "$buildDir/aarch64/MMT.app/Contents/MacOS/MMT" \
  -output "$deployDir/MMT.app/Contents/MacOS/MMT"

# Copies Qt into the application, which must have the name of its executable (see the Dockerfile)
/tmp/macdeployqt-build/bin/macdeployqt "$deployDir/MMT.app"
# macdeployqt succeeds even when it copies nothing
if [[ ! -d "$deployDir/MMT.app/Contents/Frameworks/QtWidgets.framework" ]]; then
  echo "Qt is missing in the application" >&2
  exit 1
fi
mv "$deployDir/MMT.app" "$deployDir/MeMoTo.app"

# Signs without any Apple account (ad-hoc signature). Nothing must change in the application after this
rcodesign sign "$deployDir/MeMoTo.app"

# -y keeps the symbolic links of the frameworks, otherwise the signature is broken
(cd "$deployDir" && zip -qry "$archive" MeMoTo.app)

# Publishes file to MeMoTo output dir, which may belong to another user
sudo cp "$archive" "$(printenv OUTPUT_DIR)"

echo ""
echo "Output: $(printenv OUTPUT_DIR)/$(basename "$archive")"
