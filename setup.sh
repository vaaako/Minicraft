#!/bin/bash

if [ -d "sdk" ]; then
	echo "[+] SDK already installed"
	exit
fi

export PSPDEV="$(pwd)/sdk"
export PATH="$PATH:$PSPDEV/bin"

git clone https://github.com/pspdev/pspdev /tmp/pspdev-installer
cd /tmp/pspdev-installer
./build-all.sh

echo "[+] SDK installed at $(pwd)/sdk"
