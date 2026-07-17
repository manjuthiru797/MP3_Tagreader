# 🎵 MP3 Tag Reader in C

## 📌 Brief Summary

The **MP3 Tag Reader** is a command-line application developed in **C** that reads and edits metadata stored in MP3 files. It supports **ID3v2 tags**, allowing users to view and modify information such as the song title, artist, album, genre, year, and comments without affecting the audio content.

---

# 📖 Overview

MP3 files contain metadata that stores information about the audio file, such as the title, artist, album, and release year. This metadata is stored using the **ID3v2** standard.

This project provides a simple command-line interface to read and edit MP3 metadata by directly accessing the binary structure of MP3 files. It demonstrates file handling, binary data processing, string manipulation, and modular programming in C.

The application supports two main operations:

* **View** – Display metadata stored in an MP3 file.
* **Edit** – Modify selected metadata fields while preserving the audio data.

---

# 🎯 Problem Statement

Managing MP3 metadata manually can be time-consuming, and many existing tools are platform-dependent.

The objective of this project is to develop a lightweight command-line application that can efficiently read and modify MP3 metadata by directly processing the binary file structure using the C programming language.

---

# 📂 Datasets

No external datasets are required.

The project uses:

* MP3 files containing ID3v2 metadata
* Updated MP3 file after editing metadata

Example:

```text
song.mp3
updated_song.mp3
```

---

# 🛠️ Tools and Technologies Used

### Programming Language

* C

### Operating System

* Linux (Ubuntu)

### Compiler

* GCC

### Development Tools

* VS Code / Vim
* Makefile
* Git & GitHub

### Concepts Used

* File Handling
* Binary File Processing
* String Manipulation
* Structures
* Command Line Arguments
* Dynamic Memory Management
* Modular Programming

---

# ⚙️ Methods

### View Operation

1. Open the MP3 file.
2. Verify the ID3v2 header.
3. Read each metadata frame.
4. Display information such as:

   * Title
   * Artist
   * Album
   * Year
   * Genre
   * Comments

### Edit Operation

1. Open the MP3 file.
2. Locate the required metadata frame.
3. Replace the existing value with the new value.
4. Preserve the remaining audio data.
5. Save the updated MP3 file.

---

# 💡 Key Insights

* Learned the internal structure of MP3 files and ID3v2 tags.
* Improved understanding of binary file processing.
* Gained experience with file pointers and memory management.
* Strengthened modular programming and debugging skills.
* Understood how multimedia metadata is organized and updated.

---

# 📤 Output

### View Metadata

```text
$ ./mp3_tag_reader -v song.mp3

Title   : Shape of You
Artist  : Ed Sheeran
Album   : Divide
Year    : 2017
Genre   : Pop
Comments: Sample Song
```

### Edit Metadata

```text
$ ./mp3_tag_reader -e -t "Perfect" song.mp3

Title updated successfully.
```

---

# 🚀 How to Run This Project

### Clone Repository

```bash
git clone https://github.com/yourusername/mp3-tag-reader.git
```

### Navigate to Project Folder

```bash
cd mp3-tag-reader
```

### Compile

```bash
gcc *.c -o mp3_tag_reader
```

or

```bash
make
```

### View MP3 Metadata

```bash
./mp3_tag_reader -v song.mp3
```

### Edit MP3 Metadata

Update Title

```bash
./mp3_tag_reader -e -t "New Song" song.mp3
```

Update Artist

```bash
./mp3_tag_reader -e -a "New Artist" song.mp3
```

Update Album

```bash
./mp3_tag_reader -e -A "New Album" song.mp3
```

Update Year

```bash
./mp3_tag_reader -e -y "2025" song.mp3
```

Update Genre

```bash
./mp3_tag_reader -e -g "Rock" song.mp3
```

Update Comments

```bash
./mp3_tag_reader -e -c "Updated using MP3 Tag Reader" song.mp3
```

---

# ✅ Result and Conclusion

The MP3 Tag Reader successfully reads and updates ID3v2 metadata stored in MP3 files without affecting the audio content. The project demonstrates efficient binary file manipulation, accurate metadata parsing, and reliable file updating using C. It strengthened my understanding of multimedia file formats, low-level programming, and modular software development.

---

# 🔮 Future Work

* Support ID3v1 and ID3v2.4 tags.
* Add album artwork (cover image) editing.
* Support batch editing of multiple MP3 files.
* Develop a graphical user interface (GUI).
* Add Unicode (UTF-8) metadata support.
* Display audio properties such as bitrate, duration, and sample rate.
* Extend support to additional audio formats like WAV, FLAC, and AAC.

---

# 👩‍💻 Author

**Manjusha Thiruveedhula**

Electronics and Communication Engineering

**Areas of Interest**

* Embedded Systems
* C Programming
* Linux
* IoT
* Multimedia File Processing
* Software Development

---

# 📫 Contact

* **LinkedIn:** https://www.linkedin.com/in/your-profile
* **GitHub:** https://github.com/yourusername
* **Email:** [your-email@example.com](mailto:your-email@example.com)

---

⭐ If you found this project useful, consider giving it a **Star** on GitHub!

