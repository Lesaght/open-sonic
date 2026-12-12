#!/bin/sh
# Verify that the required local directory layout is present.

for dir in res levels bin audio_source; do
    if [ ! -d "$dir" ]; then
        echo "ERROR: required directory '$dir/' is missing." >&2
        exit 1
    fi
    echo "OK: directory '$dir/' exists."
done

if [ -z "$(ls -A audio_source 2>/dev/null)" ]; then
    echo "ERROR: directory 'audio_source/' is empty." >&2
    exit 1
fi
echo "OK: directory 'audio_source/' is non-empty."

echo "All required local assets are present."
exit 0
