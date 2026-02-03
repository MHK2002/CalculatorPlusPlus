# Calculator++ - Advanced Scientific Calculator

![Build Status](https://github.com/kingkhan/Calculator++/workflows/Build%20and%20Test/badge.svg)
![License](https://img.shields.io/badge/license-MIT-blue.svg)
![C++](https://img.shields.io/badge/C%2B%2B-17-brightgreen.svg)
![Qt5](https://img.shields.io/badge/Qt-5.15-green.svg)

A beautiful, modern scientific calculator built with C++ and Qt5. Features a sleek dark theme, comprehensive keyboard support, calculation history, memory functions, and scientific operations.

## ✨ Features

### Phase 1: Essentials
- **Keyboard Support** - Full keyboard input for numbers, operators, and special functions
- **Calculation History** - Track and revisit all calculations with easy-to-read history panel
- **Memory Functions** - M+, M-, MR (Memory Recall), MC (Memory Clear)
- **Clipboard Integration** - Copy results to clipboard with one click

### Phase 2: Scientific
- **Scientific Mode** - Toggle between basic and advanced calculator modes
- **Advanced Functions**:
  - Square root (√)
  - Power operations (x^y, x²)
  - Factorial (x!)
  - Trigonometric: sin, cos, tan (in degrees)
  - Logarithmic: log₁₀, ln
  - Pi constant

### Phase 3: Professional
- **Beautiful Dark Theme** - Neon green accents on dark background for reduced eye strain
- **Error Handling** - Comprehensive error messages (division by zero, invalid operations)
- **Keyboard Shortcuts** - Integrated help system with all shortcuts
- **Unit Tests** - Automated testing suite for calculations
- **CI/CD Pipeline** - GitHub Actions for automatic building and testing
- **Professional Documentation** - Complete setup and usage guide

## 🚀 Getting Started

### Prerequisites
- Ubuntu/Debian Linux (or compatible)
- Qt 5.15 or later
- g++ compiler (C++17 capable)
- qmake

### Installation

#### Quick Install
```bash
sudo apt-get update
sudo apt-get install qtbase5-dev qttools5-dev

# Clone and build
git clone https://github.com/kingkhan/Calculator++.git
cd Calculator++
qmake Calculator++.pro
make

# Run
./Calculator++
```

#### From Source
```bash
# Install Qt development files
sudo apt-get install qtbase5-dev qttools5-dev

# Build
cd Calculator++
qmake Calculator++.pro
make

# Optional: Install system-wide
sudo make install
```

## ⌨️ Keyboard Shortcuts

| Action | Key |
|--------|-----|
| **Numbers** | 0-9 |
| **Operations** | `+` `-` `*` `/` |
| **Calculate** | `Return` or `Enter` |
| **Delete Last** | `Backspace` |
| **Clear All** | `C` |
| **Scientific Mode** | `M` |
| **History Panel** | `H` |
| **Copy Result** | `Ctrl+C` |
| **Decimal Point** | `.` or `,` |

## 🔬 Scientific Functions

**When in Scientific Mode:**
- `√` - Square root
- `x²` - Square a number
- `x^y` - Raise to power
- `x!` - Factorial
- `sin/cos/tan` - Trigonometric (in degrees)
- `log` - Base-10 logarithm
- `ln` - Natural logarithm
- `π` - Pi constant (3.14159...)

## 💾 Memory Functions

- **M+** - Add current value to memory
- **M-** - Subtract current value from memory
- **MR** - Recall value from memory
- **MC** - Clear memory
- **Display** - Shows current memory value in top-left corner

## 📊 Calculation History

- Automatically tracked and displayed in right panel
- Click "History" button to show/hide
- Stores up to 50 calculations
- Easy reference for previous operations
- Clear entire history with "Clear History" button

## 🎨 Design Highlights

- **Dark Theme**: Reduces eye strain during extended use
- **Neon Green Accents**: Modern, cyberpunk aesthetic
- **Responsive Buttons**: Visual feedback on hover and click
- **Large Display**: Easy-to-read results (22pt font)
- **Organized Layout**: Intuitive button arrangement

## 🧪 Testing

Run the automated test suite:

```bash
cd tests
qmake CONFIG+=debug_and_release
make
./test_calculator
```

Tests cover:
- Basic arithmetic operations
- Scientific functions
- Edge cases (negative roots, division by zero)
- Memory operations

## 🔧 Build with Qt Creator

1. Open `Calculator++.pro` in Qt Creator
2. Press `Ctrl+B` to build
3. Press `Ctrl+R` to run
4. Keyboard shortcuts available in Help menu

## 📦 Project Structure

```
Calculator++/
├── src/
│   ├── main.cpp              # Application entry point
│   ├── calculator.cpp         # Core calculator logic
│   └── calculator.h           # Calculator class definition
├── tests/
│   └── test_calculator.cpp    # Unit tests
├── .github/
│   └── workflows/
│       └── build.yml          # GitHub Actions CI/CD
├── Calculator++.pro           # Qt project file
└── README.md                  # This file
```

## 🔄 Build Status

- **Status**: ✅ Active Development
- **Latest Build**: See [GitHub Actions](https://github.com/kingkhan/Calculator++/actions)
- **Code Quality**: cppcheck enabled in CI/CD pipeline

## 📈 Performance

- **Startup Time**: < 1 second
- **Response Time**: Instant (< 50ms)
- **Memory Usage**: ~30MB
- **No External Dependencies**: Only Qt5

## 🤝 Contributing

Contributions are welcome! Please:

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Commit changes (`git commit -m 'Add amazing feature'`)
4. Push to branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request

### Development Guidelines
- Maintain C++17 standard
- Write tests for new features
- Follow Qt coding conventions
- Update documentation

## 🐛 Known Limitations

- Trigonometric functions use degrees (not radians)
- Factorial limited to integers
- Maximum 50 history entries

## 📋 Future Enhancements

- [ ] RPN (Reverse Polish Notation) mode
- [ ] Theme customization
- [ ] Export calculations to PDF
- [ ] Equation solver
- [ ] Matrix operations
- [ ] Programming mode (binary, hex, octal)
- [ ] Cross-platform support (Windows, macOS)

## 📄 License

This project is licensed under the MIT License - see the LICENSE file for details.

## 👨‍💻 Author

**King Khan**
- GitHub: [@kingkhan](https://github.com/kingkhan)
- Portfolio: [Your Website]

## ⭐ Acknowledgments

- Qt Framework for the excellent GUI library
- Inspired by modern calculator designs
- Thanks to the open-source community

---

**Made with ❤️ for developers and calculation enthusiasts**

If you find this useful, please give it a ⭐ on GitHub!
