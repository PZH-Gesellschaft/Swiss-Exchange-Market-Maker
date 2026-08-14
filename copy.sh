#!/bin/bash

CURRENT_FILES="$(find src/TwsClient -type f -name 'meson.build')"

for file in $CURRENT_FILES; do

copy_file="../TwsClient-Template/${file#src/}"

mkdir -p "../TwsClient-Template/$(dirname "$copy_file")"

echo "cp \"$file\" \"$copy_file\""

cp "$file" "$copy_file"

done