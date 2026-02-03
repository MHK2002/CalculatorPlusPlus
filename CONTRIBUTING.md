# CONTRIBUTING.md

Thank you for your interest in contributing to Calculator++!

## Getting Started

1. Fork the repository
2. Clone your fork locally
3. Create a feature branch

## Development Setup

```bash
sudo apt-get install qtbase5-dev qttools5-dev

# Build
qmake Calculator++.pro
make
```

## Code Standards

- C++17 standard
- Follow Qt naming conventions
- Add tests for new features
- Document public functions

## Testing

Before submitting:

```bash
cd tests
make
./test_calculator
```

## Pull Request Process

1. Update README.md if needed
2. Add tests for new functionality
3. Ensure all tests pass
4. Provide clear commit messages

## Reporting Bugs

Include:
- OS version
- Qt version
- Steps to reproduce
- Expected vs actual behavior

## Questions?

Open an issue or contact the maintainers.

---

Thanks for contributing! 🚀
