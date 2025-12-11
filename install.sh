#!/usr/bin/env bash

cp $MESON_BUILD_ROOT/slug_renamer $HOME/.local/bin
mkdir -p $XDG_DATA_HOME/slug_renamer
cp $MESON_SOURCE_ROOT/resources/* $XDG_DATA_HOME/slug_renamer

