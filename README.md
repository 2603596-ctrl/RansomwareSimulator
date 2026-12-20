# Ransomware Simulator (Console & Qt6 GUI)

An educational cybersecurity simulator built in C++ and Qt6 for the **Introduction to Cybersecurity** semester project. It demonstrates ransomware encryption behavior safely inside an isolated `./SandboxFiles` directory using a symmetric XOR cipher without affecting host system files.

## Project Structure
- `main.cpp` — Terminal/console version with interactive menu options.
- `ransomwareGUI/` — Qt6 graphical desktop application (`main.cpp` and `ransomwareGUI.pro`).

## How to Build & Run on Linux

### Prerequisites
```bash
sudo apt update
sudo apt install g++ qt6-base-dev -y

```

### 1. Console Version
```bash
g++ main.cpp -o simulator
./simulator
```

### 2. Qt6 GUI Version
```bash
cd ransomwareGUI
qmake6 ransomwareGUI.pro
make
./RansomwareGUI
```



