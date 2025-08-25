# 🔐 AES-256 File Encryptor/Decryptor (C++ + OpenSSL)

This is a simple C++ project that encrypts and decrypts files using **AES-256 in CBC mode** with OpenSSL.

---

## 🚀 Features
- AES-256-CBC encryption
- Random IV generation
- PKCS#7 padding
- Simple CLI menu (Encrypt/Decrypt)

---

## 🛠️ Build Instructions

### Requirements
- CMake
- g++ / clang++
- OpenSSL development libraries

### Linux / macOS
```bash
git clone https://github.com/yourusername/AES-File-Encryptor.git
cd AES-File-Encryptor
mkdir build && cd build
cmake ..
make
./aes_encryptor
```

### Windows (MSYS2/MinGW)
```bash
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-openssl cmake
git clone https://github.com/yourusername/AES-File-Encryptor.git
cd AES-File-Encryptor
mkdir build && cd build
cmake -G "MinGW Makefiles" ..
mingw32-make
./aes_encryptor.exe
```

---

## 📂 Example Usage

```bash
./aes_encryptor
1. Encrypt
2. Decrypt
Choose: 1
Input file: secret.txt
Output file: secret.enc
```