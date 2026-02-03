# Calculator++ - Build Instructions

## Quick Start

```bash
sudo apt-get install qtbase5-dev qttools5-dev
qmake Calculator++.pro
make
./Calculator++
```

## Detailed Setup

### 1. Install Dependencies

**Ubuntu/Debian:**
```bash
sudo apt-get update
sudo apt-get install -y build-essential qtbase5-dev qttools5-dev qt5-qmake
```

**Fedora:**
```bash
sudo dnf install qt5-qtbase-devel qt5-qttools-devel
```

### 2. Build the Project

```bash
# Generate makefiles
qmake Calculator++.pro

# Compile
make

# Optional: Clean build
make distclean
qmake Calculator++.pro
make
```

### 3. Run

```bash
./Calculator++
```

Or install system-wide:
```bash
sudo make install
```

## Troubleshooting

**Error: "qmake: command not found"**
- Install Qt tools: `sudo apt-get install qt5-qmake`

**Error: "cannot find -lQt5Gui"**
- Install Qt libs: `sudo apt-get install libqt5gui5 libqt5core5a`

**Compilation errors**
- Clean and rebuild: `make distclean && qmake && make`
- Check C++17 support: `g++ --version`

## Building in Qt Creator

1. File → Open File or Project
2. Select `Calculator++.pro`
3. Configure with default settings
4. Build (Ctrl+B)
5. Run (Ctrl+R)

## Running Tests

```bash
cd tests
qmake
make
./test_calculator
```

## Development Build

For debugging:
```bash
qmake CONFIG+=debug
make
gdb ./Calculator++
```

## Release Build

For optimization:
```bash
qmake CONFIG+=release
make
strip ./Calculator++
```

---

Need help? Check README.md or open an issue!