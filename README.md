# 🔐 Steganography using LSB Encoding (C Project)

## 📌 Overview

This project implements **Steganography** using the **Least Significant Bit (LSB)** technique in C.
It allows users to securely **hide (encode)** and **extract (decode)** secret data inside a `.bmp` image file.

---

## 🚀 Features

### 🔒 Encoding

* Hide secret files (`.txt`, `.c`, `.sh`) inside a `.bmp` image
* Validates input files and formats
* Checks image capacity before encoding
* Embeds:

  * Magic string (for validation)
  * File extension and size
  * Secret file size and data
* Preserves original image quality

### 🔓 Decoding

* Extract hidden data from encoded `.bmp` image
* Verifies magic string
* Recovers:

  * File extension
  * File size
  * Original file content
* Reconstructs the hidden file accurately

---

## ⚙️ How It Works

### 🧠 LSB Encoding

Each byte of secret data is stored in the **Least Significant Bits** of image pixels:

* 1 byte of data → 8 bytes of image modified
* Minimal visual distortion

---

## 🛠️ Project Structure

```
.
├── encode.c
├── decode.c
├── common.h
├── encode.h
├── decode.h
├── main.c
└── README.md
```

---

## 🧪 Usage

### ▶️ Compile

```bash
gcc *.c
```

---

### 🔐 Encoding

```bash
./a.out -e <input.bmp> <secret_file> <output.bmp>
```

📌 Example:

```bash
./a.out -e beautiful.bmp secret.txt edwin.bmp
```

---

### 🔓 Decoding

```bash
./a.out -d <stego_image.bmp>
```

📌 Example:

```bash
./a.out -d edwin.bmp
```

---

## 📋 Sample Output

### Encoding

```
INFO: ## Encoding Procedure Started ##
INFO: Opening required files
INFO: Encoding Magic String Signature
INFO: Encoding File Extension
INFO: Encoding File Size
INFO: Encoding File Data
INFO: ## Encoding Done Successfully ##
```

---

### Decoding

```
INFO: ## Decoding Procedure Started ##
INFO: Decoding Magic String
INFO: Decoding File Extension
INFO: Decoding File Size
INFO: Decoding File Data
INFO: ## Decoding Done Successfully ##
```

---

## 📂 Supported Formats

| Type        | Supported           |
| ----------- | ------------------- |
| Image       | `.bmp`              |
| Secret File | `.txt`, `.c`, `.sh` |

---

## 🧩 Key Functions

### Encoding

* `check_operation_type()` – Determine mode (encode/decode)
* `read_and_validation_encode_args()` – Validate inputs
* `check_capacity()` – Ensure image can store data
* `encode_byte_to_lsb()` – Encode data into image
* `encode_magic_string()` – Embed identifier
* `encode_data_to_image()` – Embed secret file

### Decoding

* `read_and_validate_decode_args()` – Validate inputs
* `decode_byte_from_lsb()` – Extract data
* `decode_magic_string()` – Verify encoded image
* `decode_data_from_image()` – Recover secret file

---

## 💡 Applications

* Secure communication
* Digital watermarking
* Data hiding for privacy
* Military/intelligence communication
* Banking security systems

---

## ⚠️ Limitations

* Supports only `.bmp` images
* Limited by image size
* Detectable with advanced analysis

---

## 👨‍💻 Author

**Edwin Shaji Varghese**
B.Tech Electrical and Electronics Engineering

---


## ⭐ Future Improvements

* Support for PNG/JPEG
* GUI interface
* Encryption before embedding
* Audio/video steganography

---

## 📜 License

This project is for educational purposes.
