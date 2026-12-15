#!/bin/zsh
# 这个脚本仅在独立的无声示例中使用。从样片中间选取镜头，禁止覆盖已有输出。
set -eu
cd "${0:A:h}"
mode="${1:-stills}"
case "$mode" in
  stills|clip|build) ;;
  *) print -u2 "用法为 zsh demo.zsh [stills 或 clip 或 build]"; exit 2 ;;
esac
for needed in clang++ python3; do
  command -v "$needed" >/dev/null || {print -u2 "需要安装 $needed";exit 2;}
done
test -f /opt/homebrew/opt/ffmpeg/include/libavcodec/avcodec.h || { print -u2 "请检查本机 Homebrew 的 ffmpeg 开发头文件位置"; exit 2; }
mkdir -p Film/score Film/review Film/build
python3 Film/source/wordmark.py
zsh Film/source/build.sh
[[ "$mode" == build ]] && exit 0
prefix="Film/review/scene-$(date +%Y%m%d-%H%M%S)"
if [[ "$mode" == clip ]]; then
  ./Film/build/evolution -from 6470 -to 6590 -fps 60 -w 960 -q 1 -n 2 -shutter 0.52 -kbps 12000 -out "$prefix.mp4"
  print "无声钟城演示  $prefix.mp4"
else
  ./Film/build/evolution -frames 907,4207,5524,6528,6931,8337,8719 -w 1280 -q 2 -n 4 -shutter 0.52 -out "$prefix"
  print "七张演示图已写入 Film/review"
fi
