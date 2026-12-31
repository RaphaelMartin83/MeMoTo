# syntax=docker/dockerfile:1

# Compiles, packages and signs MeMoTo for macOS from linux
FROM stateoftheartio/qt6:6.7-macos-aqt

# Installs missing libraries and tools
RUN sudo apt-get update \
	&& sudo apt-get install -y python3-pip zip \
	&& sudo python3 -m pip install aqtinstall==3.1.13 \
	&& sudo aqt install-qt -O /opt/Qt mac desktop 6.7.0 clang_64 -m qtwebsockets

# Compiles macdeployqt for linux, and moc because the one of Qt for macOS does not run here
# On linux, macdeployqt does not know how to find the executable of the application and copies nothing.
# It is patched to look for it with the name of the application: MMT.app/Contents/MacOS/MMT
RUN curl -fL -o /tmp/qtbase-src.tar.xz "https://download.qt.io/archive/qt/6.7/6.7.0/submodules/qtbase-everywhere-src-6.7.0.tar.xz" \
	&& tar -C /tmp -xf /tmp/qtbase-src.tar.xz \
	&& rm -f /tmp/qtbase-src.tar.xz \
	&& sed -i '/^QString findAppBinary/,/^}/s|^    QString binaryPath;$|    QString binaryPath = appBundlePath + "/Contents/MacOS/" + QFileInfo(appBundlePath).completeBaseName();|' \
		/tmp/qtbase-everywhere-src-6.7.0/src/tools/macdeployqt/shared/shared.cpp \
	&& grep -q completeBaseName /tmp/qtbase-everywhere-src-6.7.0/src/tools/macdeployqt/shared/shared.cpp \
	&& cmake -S "/tmp/qtbase-everywhere-src-6.7.0" -G Ninja -B /tmp/macdeployqt-build -DQT_FEATURE_macdeployqt=ON -DQT_FEATURE_network=OFF -DQT_FEATURE_gui=OFF -DQT_FEATURE_concurrent=OFF -DQT_FEATURE_sql=OFF -DQT_FEATURE_dbus=OFF -DQT_FEATURE_testlib=OFF -DQT_FEATURE_printsupport=OFF -DQT_FEATURE_androiddeployqt=OFF -DBUILD_SHARED_LIBS=OFF \
	&& cmake --build /tmp/macdeployqt-build \
	&& sudo cp /tmp/macdeployqt-build/libexec/moc /opt/Qt/6.7.0/macos/./libexec/moc

# macdeployqt looks for the plugins where it would have been installed
RUN sudo mkdir -p /usr/local/Qt-6.7.0 \
	&& sudo ln -s /opt/Qt/6.7.0/macos/plugins /usr/local/Qt-6.7.0/plugins

# rcodesign signs macOS applications from linux
# See https://github.com/indygreg/apple-platform-rs
ARG RCODESIGN_VERSION=0.29.0
ARG RCODESIGN_SHA256=dbe85cedd8ee4217b64e9a0e4c2aef92ab8bcaaa41f20bde99781ff02e600002
RUN curl -fL -o /tmp/rcodesign.tar.gz "https://github.com/indygreg/apple-platform-rs/releases/download/apple-codesign/${RCODESIGN_VERSION}/apple-codesign-${RCODESIGN_VERSION}-x86_64-unknown-linux-musl.tar.gz" \
	&& echo "${RCODESIGN_SHA256}  /tmp/rcodesign.tar.gz" | sha256sum -c - \
	&& sudo tar -C /usr/local/bin --strip-components=1 -xzf /tmp/rcodesign.tar.gz "apple-codesign-${RCODESIGN_VERSION}-x86_64-unknown-linux-musl/rcodesign" \
	&& rm -f /tmp/rcodesign.tar.gz

ENV OUTPUT_DIR="/var/mmt" \
	MMT_TAG="v0.0.0"

# Repo is expected to be mapped in /var/mmt
ENTRYPOINT ["/bin/bash", "/var/mmt/toolchains/macosx/build.sh"]
