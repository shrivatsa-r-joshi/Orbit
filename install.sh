
#!/usr/bin/env bash
set -euo pipefail

REPO="https://github.com/shrivatsa-r-joshi/Orbit"
INSTALL_DIR="$HOME/.local/bin"
TMP_DIR="$(mktemp -d)"

trap 'rm -rf "$TMP_DIR"' EXIT

echo "🚀 Installing Orbit..."

# Download the source code
curl -fsSL "$REPO/archive/refs/heads/main.tar.gz" \
  -o "$TMP_DIR/orbit.tar.gz"

# Extract
mkdir "$TMP_DIR/source"
tar -xzf "$TMP_DIR/orbit.tar.gz" \
  --strip-components=1 \
  -C "$TMP_DIR/source"

# Check dependencies
command -v cmake >/dev/null || {
  echo "Error: CMake is required."
  exit 1
}

command -v c++ >/dev/null || {
  echo "Error: A C++ compiler is required."
  exit 1
}

# Build Orbit
cmake -S "$TMP_DIR/source" -B "$TMP_DIR/build"
cmake --build "$TMP_DIR/build" -j

# Install
mkdir -p "$INSTALL_DIR"
install -m 755 "$TMP_DIR/build/orbit" "$INSTALL_DIR/orbit"

echo "✅ Orbit installed successfully!"

# Tell the user how to start it
case ":$PATH:" in
  *":$INSTALL_DIR:"*)
    echo "Type 'orbit' to start."
    ;;
  *)
    echo "Add $INSTALL_DIR to your PATH, then open a new terminal:"
    echo "  echo 'export PATH=\"\$HOME/.local/bin:\$PATH\"' >> ~/.zshrc"
    ;;
esac
