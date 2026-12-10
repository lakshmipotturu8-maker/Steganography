# Image Steganography

## 📌 About the Project

Image Steganography is a C programming project that focuses on hiding secret messages inside BMP images using the Least Significant Bit (LSB) technique.

The main idea of this project is to transfer information secretly by storing text data inside an image. The hidden message can later be extracted using the decoding process without making noticeable changes to the original image.

## ✨ Features

- **Encode:** Hide secret text messages inside BMP images.
- **Decode:** Retrieve the hidden message from an encoded image.
- **LSB Technique:** Uses Least Significant Bit operations to store data.
- **BMP Support:** Works with BMP image files.
- **File Handling:** Reads and writes image and text files.
- **Command-Line Interface:** Allows users to perform encoding and decoding through commands.

## 🛠️ Technologies Used

- C Programming
- File Handling
- Pointers
- Bitwise Operations
- LSB Technique
- BMP Image Processing

## 💻 How to Run the Project

### Encoding

Use the following command to hide a secret message inside an image:

```bash
./a.out -e beautiful.bmp secret.txt output.bmp
```

### Decoding

Use this command to retrieve the hidden message:

```bash
./a.out -d output.bmp
```

## 🎯 Learning Outcomes

While working on this project, I got practical experience in:

- Understanding how image steganography works.
- Using bitwise operations in C.
- Working with file handling concepts.
- Handling BMP image data.
- Implementing encoding and decoding logic.
- Improving problem-solving skills through practical implementation.

## 👨‍💻 Author

 Lakshmi Potturu

ECE Graduate | C Programming | Embedded Systems | Data Structures

---

⭐ Thank you for visiting my project!
