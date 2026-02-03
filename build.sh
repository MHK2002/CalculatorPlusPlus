#!/bin/bash
# Calculator++ Quick Build & Run Script

echo "╔════════════════════════════════════════════╗"
echo "║     Calculator++ Build & Run Script        ║"
echo "╚════════════════════════════════════════════╝"
echo ""

# Check if qmake is installed
if ! command -v qmake &> /dev/null; then
    echo "❌ qmake not found. Installing Qt5 development tools..."
    sudo apt-get update
    sudo apt-get install -y qtbase5-dev qttools5-dev qt5-qmake
fi

# Check if we're in the right directory
if [ ! -f "Calculator++.pro" ]; then
    echo "❌ Error: Calculator++.pro not found!"
    echo "Please run this script from the Calculator++ root directory."
    exit 1
fi

echo "✅ Prerequisites check passed"
echo ""

# Clean previous build (optional)
if [ "$1" == "clean" ]; then
    echo "🧹 Cleaning previous build..."
    make distclean
    echo ""
fi

# Build
echo "🔨 Building Calculator++..."
qmake Calculator++.pro
make

if [ ! -f "Calculator++" ]; then
    echo "❌ Build failed!"
    exit 1
fi

echo ""
echo "✅ Build successful!"
echo ""
echo "📊 Project Structure:"
echo "   src/          - Source code"
echo "   tests/        - Unit tests"
echo "   .github/      - CI/CD workflows"
echo ""
echo "🚀 Launching Calculator++..."
./Calculator++ &
echo ""
echo "⌨️  Quick Tips:"
echo "   • Press 'H' to show/hide history"
echo "   • Press 'M' for scientific mode"
echo "   • Press '?' or click 'Help' for shortcuts"
echo "   • Use Ctrl+C to copy results"
echo ""
