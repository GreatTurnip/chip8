# CHIP-8 Emulator (C + SDL2)

A simple CHIP-8 emulator written in C using SDL2 for graphics and input handling.  
This project emulates the classic CHIP-8 virtual machine and can run CHIP-8 ROMs like *Pong* and *Octojam titles*.

---

## 🚀 Features

- CHIP-8 CPU emulation
- 64x32 monochrome display scaled for modern screens
- Keyboard input mapped to CHIP-8 keypad
- Timer system (delay + sound timer)
- SDL2-based rendering
- Configurable CPU speed and FPS

---

## 🧠 What is CHIP-8?

CHIP-8 is a simple interpreted programming language from the 1970s used on early microcomputers. It is often used as a beginner emulator project because of its simplicity.

---

## 🛠️ Requirements

- GCC or Clang
- SDL2 development libraries

### Install SDL2 (Ubuntu/Debian)
```bash
sudo apt update
sudo apt install libsdl2-dev
```

---

## ⚙️ Build Instructions

Compile the project using:

```bash
gcc main.c chip8.c -o chip8 -lSDL2
```

---

## ▶️ How to Run

```bash
./chip8 path/to/rom.ch8
```

Example:
```bash
./chip8 pong.rom
```

---

## 🎮 Controls

CHIP-8 keypad mapped to your keyboard:

```
CHIP-8 → Keyboard
1 2 3 C → 1 2 3 4
4 5 6 D → Q W E R
7 8 9 E → A S D F
A 0 B F → Z X C V
```

Additional:
- ESC → Quit emulator

---

## 🧩 Project Structure

```
chip8/
├── chip8.c        # CPU + emulator logic
├── chip8.h        # CHIP-8 definitions and structs
├── main.c         # SDL2 window, input, and game loop
├── chip8          # compiled binary (optional)
```

---

## ⚡ Configuration

You can tweak performance in `main.c`:

```c
#define SCALE 10
#define FPS 60
#define CPU_SPEED 10
```

---

## 📌 Notes

- ROM files (.ch8) are not included in the repository.
- Sound is currently simulated using terminal beep (`\a`).
- This is a learning-focused emulator, not cycle-perfect.

---

## 🧑‍💻 Future Improvements

- Add proper audio via SDL audio API
- Add debugger (step execution, registers view)
- Save/load state
- Improve cycle accuracy

---

## 📜 License

This project is open-source for learning purposes.