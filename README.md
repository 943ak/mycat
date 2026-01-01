# mycat – A UNIX `cat` Clone in C

`mycat` is a lightweight reimplementation of the UNIX `cat` command,
written in C using low-level POSIX system calls.

This project was built to deeply understand file descriptors, I/O
redirection, and UNIX process I/O behavior.

---

## ✨ Features

- Read from standard input or files
- Concatenate multiple files
- Line numbering (`-n`)
- Input redirection (`<`)
- Output redirection (`>`)
- Output append (`>>`)
- Manual page (`man mycat`)

---

## 🛠️ Implementation Details

- Language: **C**
- System calls used:
  - `open()`
  - `read()`
  - `write()`
  - `close()`
  - `dup2()`
- No stdio buffering (`fopen`, `fgets`) — raw UNIX I/O

---

## 🚀 Build & Run

### Build
```bash
make

## Run

./mycat file.txt
./mycat -n file.txt
./mycat < input.txt > output.txt
./mycat >> output.txt
