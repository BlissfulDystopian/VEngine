#!/bin/bash

# Creates a macOS .icns icon from any image file
# Usage: ./create_icon.sh <source_image> [output_name]
# Example: ./create_icon.sh resource/texture/earth.jpg AppIcon

set -e

SOURCE_IMAGE="$1"
OUTPUT_NAME="${2:-AppIcon}"
PROJECT_DIR="$(cd "$(dirname "$0")" && pwd)"
OUTPUT_DIR="${PROJECT_DIR}/resource"
ICONSET_DIR="${OUTPUT_DIR}/${OUTPUT_NAME}.iconset"

if [ -z "$SOURCE_IMAGE" ]; then
    echo "Usage: ./create_icon.sh <source_image> [output_name]"
    echo "Example: ./create_icon.sh resource/texture/icon/orbits.png AppIcon"
    exit 1
fi

if [ ! -f "$SOURCE_IMAGE" ]; then
    echo "Error: Source image not found: $SOURCE_IMAGE"
    exit 1
fi

echo "Creating icon from: $SOURCE_IMAGE"

# Clean up any existing iconset
rm -rf "$ICONSET_DIR"
mkdir -p "$ICONSET_DIR"

# Generate all required icon sizes with proper PNG format
sips -s format png -z 16 16       "$SOURCE_IMAGE" --out "${ICONSET_DIR}/icon_16x16.png"      2>/dev/null
sips -s format png -z 32 32       "$SOURCE_IMAGE" --out "${ICONSET_DIR}/icon_16x16@2x.png"   2>/dev/null
sips -s format png -z 32 32       "$SOURCE_IMAGE" --out "${ICONSET_DIR}/icon_32x32.png"      2>/dev/null
sips -s format png -z 64 64       "$SOURCE_IMAGE" --out "${ICONSET_DIR}/icon_32x32@2x.png"   2>/dev/null
sips -s format png -z 128 128     "$SOURCE_IMAGE" --out "${ICONSET_DIR}/icon_128x128.png"    2>/dev/null
sips -s format png -z 256 256     "$SOURCE_IMAGE" --out "${ICONSET_DIR}/icon_128x128@2x.png" 2>/dev/null
sips -s format png -z 256 256     "$SOURCE_IMAGE" --out "${ICONSET_DIR}/icon_256x256.png"    2>/dev/null
sips -s format png -z 512 512     "$SOURCE_IMAGE" --out "${ICONSET_DIR}/icon_256x256@2x.png" 2>/dev/null
sips -s format png -z 512 512     "$SOURCE_IMAGE" --out "${ICONSET_DIR}/icon_512x512.png"    2>/dev/null
sips -s format png -z 1024 1024   "$SOURCE_IMAGE" --out "${ICONSET_DIR}/icon_512x512@2x.png" 2>/dev/null

# Convert to icns
iconutil -c icns "$ICONSET_DIR" -o "${OUTPUT_DIR}/${OUTPUT_NAME}.icns"

# Clean up iconset folder
rm -rf "$ICONSET_DIR"

echo "Icon created: ${OUTPUT_DIR}/${OUTPUT_NAME}.icns"
