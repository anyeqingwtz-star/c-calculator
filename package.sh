#!/bin/bash
# 打包脚本：生成通用二进制、.app 双击启动包、zip 分享包
set -e
cd "$(dirname "$0")"

OUT=dist
APP_NAME="计算器"
BIN_NAME="calc"

rm -rf "$OUT"
mkdir -p "$OUT"

# 1. 通用二进制：arm64 + x86_64 合并，Release 优化，去掉调试符号
gcc -O2 -Wall -Wextra -arch arm64 -arch x86_64 \
    main.c calc.c -o "$OUT/$BIN_NAME" -lm
strip -S "$OUT/$BIN_NAME"
codesign --force --sign - "$OUT/$BIN_NAME"

# 2. .app 包：双击后自动打开终端运行
APP="$OUT/$APP_NAME.app"
mkdir -p "$APP/Contents/MacOS" "$APP/Contents/Resources"
cp "$OUT/$BIN_NAME" "$APP/Contents/Resources/$BIN_NAME"

# 入口必须是 Mach-O 二进制，LaunchServices 不接受 shell 脚本作为可执行体
gcc -O2 -Wall -arch arm64 -arch x86_64 \
    launcher.c -o "$APP/Contents/MacOS/$APP_NAME"
codesign --force --sign - "$APP/Contents/MacOS/$APP_NAME"

cat > "$APP/Contents/Info.plist" <<'PLIST'
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>CFBundleName</key>
    <string>计算器</string>
    <key>CFBundleDisplayName</key>
    <string>计算器</string>
    <key>CFBundleExecutable</key>
    <string>计算器</string>
    <key>CFBundleIdentifier</key>
    <string>com.user.calc</string>
    <key>CFBundlePackageType</key>
    <string>APPL</string>
    <key>CFBundleShortVersionString</key>
    <string>1.0</string>
    <key>CFBundleVersion</key>
    <string>1</string>
    <key>LSMinimumSystemVersion</key>
    <string>11.0</string>
    <key>NSHighResolutionCapable</key>
    <true/>
</dict>
</plist>
PLIST

codesign --force --deep --sign - "$APP"

# 3. zip 分享包
rm -f "$OUT/$APP_NAME.zip"
(cd "$OUT" && zip -qr "$APP_NAME.zip" "$APP_NAME.app" "$BIN_NAME")

echo "打包完成："
ls -lh "$OUT"
