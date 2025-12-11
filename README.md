# Simple File Encryption Tool

A command-line tool written in pure C to encrypt and decrypt files using a password.

## Features
- **XOR Encryption**: Simple and fast encryption mechanism.
- **Cross-Platform**: Configured for simple compilation on Windows.
- **Progress Tracking**: Real-time progress percentage for large files.

## Prerequisites
- A C compiler (GCC, Clang, or MSVC).
  - On Windows, `gcc` via MinGW is recommended.

## Building the Project

1. Open a terminal in the project directory.
2. Run the build script:
   ```cmd
   build.bat
   ```
   This will check for a compiler and produce `encrypt.exe`.

## How to Use

### Encryption
```cmd
encrypt.exe <input_file> <output_file> <password>
```
Example:
```cmd
encrypt.exe my_secret.txt encrypted_file.enc "SuperSecretKey"
```

### Decryption
To decrypt, simply run the tool again on the encrypted file with the same password.
```cmd
encrypt.exe encrypted_file.enc decrypted_file.txt "SuperSecretKey"
```

## Testing
You can verify the tool works by running the following commands:
1. Create a dummy file: `echo "Hello World" > test.txt`
2. Encrypt it: `encrypt.exe test.txt test.enc 123`
3. Decrypt it: `encrypt.exe test.enc test_out.txt 123`
4. Compare: `fc.exe test.txt test_out.txt`
