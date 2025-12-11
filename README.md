# Chess Game 🏰



A simple 2D Chess game built with **C++** and **SFML**. Play classic chess with drag-and-drop piece movement, turn-based gameplay, and basic rules.

---

## 🎬 Features

* Drag and drop chess pieces
* Highlight legal moves for selected piece
* Turn-based gameplay (White vs Black)
* Capture opponent pieces
* Pawn promotion (Q, R, B, N)
* Rook, Bishop, Queen, Knight, King, Pawn movement
* Basic castling

---

## ⚠️ Limitations

* Check and checkmate detection **not implemented**
* En passant **not implemented**
* No AI opponent (2-player only)
* Undo/redo moves **not available**
* No timer

---

## 🛠 Requirements

* C++17 compatible compiler
* [SFML 2.6.2](https://www.sfml-dev.org/)
* CMake 3.10+
* Windows OS (tested with MinGW & Visual Studio)

---

## 📂 Project Structure

```
ChessGame/
│
├─ src/
│   └─ main.cpp          # Game logic
├─ include/
│   └─ Piece.hpp         # Piece class & enums
├─ assets/
│   └─ pieces/           # Chess piece images
├─ CMakeLists.txt        # CMake build file
├─ README.md
└─ run.bat               # Build & run script
```

---

## 🚀 Build & Run

### Using CMake

```bash
# Configure the project
cmake -B build -S .

# Build the project
cmake --build build

# Run the game
./build/chess.exe   # Windows
# or ./build/chess   # Linux/macOS
```

### Using run.bat (Windows)

Double-click `run.bat` to configure, build, and run automatically.

---

## 👡 Controls

* **Left Click + Drag**: Move a piece
* **Release Mouse Button**: Drop the piece
* **Pawn Promotion**: Enter Q/R/B/N when prompted

---

## 🧠 How It Works

* Pieces are represented by the `Piece` class
* `isMoveLegal()` checks move validity
* Legal moves are highlighted
* Captures remove opponent pieces
* Pawn promotion updates the piece type and texture

---

## 🌟 Future Improvements

* Implement check & checkmate detection
* Add full castling and en passant rules
* Add AI opponent
* Add undo/redo functionality
* Add game timer

---


