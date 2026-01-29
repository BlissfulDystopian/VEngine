#!/bin/bash

# Build script for creating a distributable macOS .app bundle
# Usage: ./build_app.sh

set -e

APP_NAME="SolarSystem"
BUNDLE_ID="com.vengine.solarsystem"
PROJECT_DIR="$(cd "$(dirname "$0")" && pwd)"
BUILD_DIR="${PROJECT_DIR}/build"
APP_BUNDLE="${BUILD_DIR}/${APP_NAME}.app"

echo "=== Building ${APP_NAME}.app ==="

# Clean previous bundle
rm -rf "${APP_BUNDLE}"

# Create bundle structure
mkdir -p "${APP_BUNDLE}/Contents/MacOS"
mkdir -p "${APP_BUNDLE}/Contents/Resources"

# Build the executable
echo "Compiling..."
mkdir -p "${BUILD_DIR}"

# Compile glad.c
clang -std=c11 -I "${PROJECT_DIR}/include" \
    -c "${PROJECT_DIR}/include/glad/glad.c" \
    -o "${BUILD_DIR}/glad.o"

# Compile C++ sources
clang++ -std=c++17 \
    -I "${PROJECT_DIR}/header" \
    -I "${PROJECT_DIR}/src" \
    -I "${PROJECT_DIR}/include" \
    -I "/opt/homebrew/include" \
    -I "/opt/homebrew/include/GLFW" \
    ${PROJECT_DIR}/src/app/*.cpp \
    ${PROJECT_DIR}/src/core/*.cpp \
    ${PROJECT_DIR}/src/gl/*.cpp \
    ${PROJECT_DIR}/src/scene/*.cpp \
    ${PROJECT_DIR}/src/graphics/*.cpp \
    "${BUILD_DIR}/glad.o" \
    -L "/opt/homebrew/lib" \
    -lglfw \
    -framework OpenGL \
    -framework Cocoa \
    -framework IOKit \
    -framework CoreVideo \
    -o "${APP_BUNDLE}/Contents/MacOS/${APP_NAME}"

echo "Copying resources..."
# Copy resources into bundle
cp -R "${PROJECT_DIR}/resource" "${APP_BUNDLE}/Contents/Resources/"

# Copy app icon if it exists
if [ -f "${PROJECT_DIR}/resource/AppIcon.icns" ]; then
    cp "${PROJECT_DIR}/resource/AppIcon.icns" "${APP_BUNDLE}/Contents/Resources/"
    echo "App icon copied."
else
    echo "Warning: No AppIcon.icns found. Run ./create_icon.sh to create one."
fi

# Create Info.plist
echo "Creating Info.plist..."
cat > "${APP_BUNDLE}/Contents/Info.plist" << EOF
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>CFBundleDevelopmentRegion</key>
    <string>en</string>
    <key>CFBundleExecutable</key>
    <string>${APP_NAME}</string>
    <key>CFBundleIconFile</key>
    <string>AppIcon.icns</string>
    <key>CFBundleIdentifier</key>
    <string>${BUNDLE_ID}</string>
    <key>CFBundleInfoDictionaryVersion</key>
    <string>6.0</string>
    <key>CFBundleName</key>
    <string>${APP_NAME}</string>
    <key>CFBundlePackageType</key>
    <string>APPL</string>
    <key>CFBundleShortVersionString</key>
    <string>1.0</string>
    <key>CFBundleVersion</key>
    <string>1</string>
    <key>LSMinimumSystemVersion</key>
    <string>10.15</string>
    <key>NSHighResolutionCapable</key>
    <true/>
    <key>NSPrincipalClass</key>
    <string>NSApplication</string>
</dict>
</plist>
EOF

# Create PkgInfo
echo -n "APPL????" > "${APP_BUNDLE}/Contents/PkgInfo"

echo ""
echo "=== Build complete! ==="
echo "App bundle created at: ${APP_BUNDLE}"
echo ""
echo "To run: open \"${APP_BUNDLE}\""
echo ""
echo "To distribute:"
echo "  1. Right-click the .app and select 'Compress'"
echo "  2. Share the resulting .zip file"
echo ""
echo "Note: Recipients may need to right-click -> Open the first time"
echo "      (due to macOS Gatekeeper for unsigned apps)"
