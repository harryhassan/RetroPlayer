# RetroPlayer

![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=flat-square&logo=cplusplus)
![SFML 3.0](https://img.shields.io/badge/SFML-3.0.2-8CC445?style=flat-square)
![Data Structure](https://img.shields.io/badge/Data%20Structure-Circular%20Doubly%20Linked%20List-blue?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-Windows%20Console-0078D6?style=flat-square&logo=windows)

A lightweight **C++20 console music player** powered by a custom templated **Circular Doubly Linked List (`CDLL<T>`)** for seamless wrap-around playlist management and **SFML 3.0 (`sf::Music`)** for real-time audio streaming.

---

## Overview & Architecture

RetroPlayer separates playlist state management from real-time audio playback:

- **`CDLL<Track>`** ([`include/CircularDoublyLinkedList.h`](include/CircularDoublyLinkedList.h)) — A generic Circular Doubly Linked List maintaining `head` and `tail` pointers with wrap-around links (`tail->next == head`, `head->prev == tail`). This enables **`O(1)` next/previous track transitions** with continuous looping across the end and beginning of the playlist.
- **`MusicPlayer` & `Track`** ([`src/main.cpp`](src/main.cpp)) — Uses `sf::Music` to automatically probe track duration upon insertion, stream audio files asynchronously, and safely adjust the active `current` node pointer when the currently playing track is deleted.

---

## Key Features

- **Dynamic Playlist Management**
  - Insert tracks at the beginning, end, or any 1-based position
  - Delete tracks by unique Track ID (safely stops playback and advances `current` if the active track is removed)
  - Case-insensitive track search by title
  - Display the complete playlist with auto-detected duration (`mm:ss`) and total track count
- **Interactive Real-Time Playback**
  - Instant single-keystroke controls (via `_getche()` — no `Enter` required)
  - Play/Pause toggling, Stop, continuous Next/Previous circular looping, and Quit back to the main menu
- **Copy-Safe Memory Management**
  - Deep-copy constructor and destructor implemented on `CDLL<T>` to prevent memory leaks and dangling pointers

---

## Interactive Controls & Menu

### Main Menu Options
| Option | Action |
| :---: | :--- |
| `1` | Add track at the beginning of the playlist |
| `2` | Add track at the end of the playlist |
| `3` | Add track at a specific position |
| `4` | Delete track by Track ID |
| `5` | Search track by title (case-insensitive) |
| `6` | Display entire playlist |
| `7` | Count total tracks |
| `8` | Launch playback mode |
| `0` | Exit |

### Live Playback Keys (Option `8`)
| Key | Action |
| :---: | :--- |
| `p` | Play / Pause current track |
| `s` | Stop playback |
| `n` | Move to Next track (wraps from tail to head) |
| `b` | Move to Previous track (wraps from head to tail) |
| `q` | Stop playback and return to main menu |

---

## Data Structure Time Complexity (`CDLL<T>`)

| Operation | Time Complexity |
| :--- | :---: |
| Insert at beginning (`insertAtStart`) | `O(1)` |
| Insert at end (`insertAtEnd`) | `O(1)` |
| Delete at beginning (`deleteAtStart`) | `O(1)` |
| Delete at end (`deleteAtEnd`) | `O(1)` |
| Next / Previous track navigation | `O(1)` |
| Insert / Delete at arbitrary position | `O(n)` |
| Search by title or ID | `O(n)` |
| Display / Count nodes | `O(n)` |

---

## Project Structure

```text
RetroPlayer/
├── RetroPlayer.slnx                      # Visual Studio solution
├── RetroPlayer/
│   ├── RetroPlayer.vcxproj               # MSBuild project configuration (C++20 + SFML 3.0.2)
│   └── RetroPlayer.vcxproj.filters       # Solution Explorer filters
├── include/
│   └── CircularDoublyLinkedList.h        # Templated CDLL<T> implementation
├── src/
│   └── main.cpp                          # Track, MusicPlayer, menu & playback loop
├── assets/
│   └── audio/                            # Bundled sample MP3 tracks
│       ├── abtabi.mp3
│       ├── alamen.mp3
│       ├── anta.mp3
│       ├── music.mp3
│       ├── song.mp3
│       └── tune.mp3
└── README.md
```

---

## Build & Run (Visual Studio + SFML 3.0.2)

### Prerequisites
- **Windows** with **Visual Studio** (Desktop development with C++ workload, C++20 support)
- **SFML 3.0.2** (MSVC build) installed at `C:\Libraries\SFML-3.0.2`

### Setup Steps
1. Clone the repository:
   ```bash
   git clone https://github.com/harryhassan/RetroPlayer.git
   cd RetroPlayer
   ```
2. Open [`RetroPlayer.slnx`](RetroPlayer.slnx) in Visual Studio.
3. If your SFML 3.0.2 installation is not at `C:\Libraries\SFML-3.0.2`, update:
   - **Project Properties → C/C++ → General → Additional Include Directories**
   - **Project Properties → Linker → General → Additional Library Directories**
4. Set the **Working Directory** so relative audio paths (e.g., `assets/audio/abtabi.mp3`) resolve cleanly:
   - **Project Properties → Debugging → Working Directory** → `$(SolutionDir)`
5. Copy the required **SFML 3.0.2 runtime DLLs** from `<SFML>\bin\` next to your compiled executable (e.g., `x64\Debug\` or `x64\Release\`).
6. Build and run (`Ctrl + F5`). When prompted for a track path, enter paths like `assets/audio/abtabi.mp3`, `assets/audio/song.mp3`, or any local audio file supported by SFML.
