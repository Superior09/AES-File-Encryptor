// AES-256-CBC file encrypt/decrypt with PKCS#7 padding (simple, student-friendly)
// Build (MSYS2 UCRT64 shell):
//   g++ main.cpp -o filecrypt -lcrypto
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstring>
#include <openssl/aes.h>
#include <openssl/rand.h>
#include <openssl/sha.h>

using namespace std;

static const int BLK = 16;

// Derive a 32-byte key from a password/string using SHA-256
static void deriveKey32(const string& password, unsigned char key[32]) {
    SHA256(reinterpret_cast<const unsigned char*>(password.data()),
           password.size(), key);
}

// Read whole file into vector
static bool readAll(const string& path, vector<unsigned char>& buf) {
    ifstream f(path, ios::binary);
    if (!f) return false;
    f.seekg(0, ios::end);
    streamoff n = f.tellg();
    if (n < 0) return false;
    f.seekg(0, ios::beg);
    buf.resize(static_cast<size_t>(n));
    if (n > 0) f.read(reinterpret_cast<char*>(buf.data()), n);
    return true;
}

// Write whole buffer to file
static bool writeAll(const string& path, const vector<unsigned char>& buf) {
    ofstream f(path, ios::binary | ios::trunc);
    if (!f) return false;
    if (!buf.empty()) f.write(reinterpret_cast<const char*>(buf.data()), buf.size());
    return static_cast<bool>(f);
}

// Encrypt: out = [IV(16)] + AES-CBC(ciphertext with PKCS#7 padding)
void encryptFile(const string& inPath, const string& outPath, const string& password) {
    vector<unsigned char> plain;
    if (!readAll(inPath, plain)) { cerr << "Error: open/read input.\n"; return; }

    // Key + random IV
    unsigned char key[32], iv[BLK];
    deriveKey32(password, key);
    if (RAND_bytes(iv, BLK) != 1) { cerr << "Error: RAND_bytes.\n"; return; }

    // PKCS#7 padding
    size_t pad = BLK - (plain.size() % BLK);
    vector<unsigned char> padded = plain;
    padded.insert(padded.end(), pad, static_cast<unsigned char>(pad));

    // Encrypt blocks
    AES_KEY enc;
    if (AES_set_encrypt_key(key, 256, &enc) != 0) { cerr << "Error: set_encrypt_key.\n"; return; }

    vector<unsigned char> cipher(padded.size());
    unsigned char iv_work[BLK];
    memcpy(iv_work, iv, BLK);
    AES_cbc_encrypt(padded.data(), cipher.data(), padded.size(), &enc, iv_work, AES_ENCRYPT);

    // Output = IV + ciphertext
    vector<unsigned char> out;
    out.reserve(BLK + cipher.size());
    out.insert(out.end(), iv, iv + BLK);
    out.insert(out.end(), cipher.begin(), cipher.end());

    if (!writeAll(outPath, out)) { cerr << "Error: write output.\n"; return; }
    cout << "Encryption OK.\n";
}

// Decrypt: expects [IV(16)] + ciphertext (multiple of 16), removes PKCS#7 padding
void decryptFile(const string& inPath, const string& outPath, const string& password) {
    vector<unsigned char> in;
    if (!readAll(inPath, in)) { cerr << "Error: open/read input.\n"; return; }
    if (in.size() < BLK) { cerr << "Error: file too small (no IV).\n"; return; }

    // Split IV and ciphertext
    unsigned char iv[BLK];
    memcpy(iv, in.data(), BLK);
    vector<unsigned char> cipher(in.begin() + BLK, in.end());

    if (cipher.empty() || (cipher.size() % BLK) != 0) {
        cerr << "Error: ciphertext size not multiple of 16.\n"; return;
    }

    // Key
    unsigned char key[32];
    deriveKey32(password, key);

    // Decrypt
    AES_KEY dec;
    if (AES_set_decrypt_key(key, 256, &dec) != 0) { cerr << "Error: set_decrypt_key.\n"; return; }

    vector<unsigned char> plain(cipher.size());
    unsigned char iv_work[BLK];
    memcpy(iv_work, iv, BLK);
    AES_cbc_encrypt(cipher.data(), plain.data(), cipher.size(), &dec, iv_work, AES_DECRYPT);

    // Remove PKCS#7 padding (validate)
    if (plain.empty()) { cerr << "Error: empty plaintext after decrypt.\n"; return; }
    unsigned char pad = plain.back();
    if (pad == 0 || pad > BLK) { cerr << "Error: bad padding.\n"; return; }
    if (plain.size() < pad) { cerr << "Error: pad larger than data.\n"; return; }
    // Check all pad bytes
    for (size_t i = 0; i < pad; ++i) {
        if (plain[plain.size() - 1 - i] != pad) {
            cerr << "Error: padding check failed (wrong password or corrupted file).\n"; return;
        }
    }
    plain.resize(plain.size() - pad);

    if (!writeAll(outPath, plain)) { cerr << "Error: write output.\n"; return; }
    cout << "Decryption OK.\n";
}

int main() {
    cout << "1) Encrypt\n2) Decrypt\nChoice: ";
    int choice; cin >> choice;

    string inFile, outFile, password;
    cout << "Input file: ";  cin >> inFile;
    cout << "Output file: "; cin >> outFile;
    cout << "Password (any string): "; cin >> password;

    if (choice == 1) encryptFile(inFile, outFile, password);
    else if (choice == 2) decryptFile(inFile, outFile, password);
    else cerr << "Invalid choice.\n";
    return 0;
}
