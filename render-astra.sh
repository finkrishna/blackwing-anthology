#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
clang++ -std=c++17 -O3 -ffast-math astra.cpp -o "$tmp/render"
for id in "${@:-4 5 6}"; do
 for n in $id; do
  folder=(ep0"$n"-*)
  echo "Rendering $folder"
  ffmpeg -v error -i "$folder/still-master.png" -vf scale=900:1600:flags=lanczos -pix_fmt rgb24 -f rawvideo - |
  "$tmp/render" "$n" |
  ffmpeg -v error -f rawvideo -pix_fmt rgb24 -s 900x1600 -r 24 -i - -c:v libx264 -preset veryfast -crf 16 -pix_fmt yuv420p -movflags +faststart -y "$tmp/movie.mp4"
  mv "$tmp/movie.mp4" "$folder/astra.mp4"
 done
done
