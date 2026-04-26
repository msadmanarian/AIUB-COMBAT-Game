<div align="center">
  
  <img src="https://img.shields.io/badge/OpenGL-4.5-blue?logo=opengl" alt="OpenGL"/>
  <img src="https://img.shields.io/badge/freeglut-3.2.1-brightgreen" alt="freeglut"/>
  <img src="https://img.shields.io/badge/C%2B%2B-11-blue" alt="C++"/>
  <img src="https://img.shields.io/badge/Platform-Windows%20%7C%20Linux-lightgrey" alt="Platform"/>
  
  <h1>⚔️ AIUB COMBAT ⚔️</h1>
  <h3>A 2D Side‑Scrolling Fighting Game built with OpenGL & freeglut</h3>
  
  <p>
    <i>“I became a living shadow… a faceless silhouette. Now I must hunt down the demons I freed.”</i>
  </p>
</div>

---

## 🎮 **About the Game**

**AIUB COMBAT** is a complete 2D fighting game developed as a final project for a Computer Graphics course. You play as a **cursed shadow warrior** who must defeat demons across three acts and ultimately face an intergalactic conqueror. The game features:

- 🧍 **Articulated characters** – moving arms, legs, and a knife weapon
- 🎬 **Story prologue** with atmospheric text
- ⚡ **Real‑time combat** – light / heavy attacks, blocking, combos, stun
- 🤖 **Enemy AI** – approaches, attacks, blocks, retreats
- 🌙 **Eclipse mode** – harder difficulty, faster & stronger enemies
- 🏆 **Highscore system** – saves your best combo (win streak)
- 🎛️ **Game guide & menu** – intuitive controls and information

<div align="center">
  
  <!-- Add actual screenshots here later -->
  <img src="https://via.placeholder.com/800x400?text=Fighting+Scene" width="80%" alt="Gameplay preview"/>
  <br/>
  <i>Screenshot placeholder – replace with your own game capture</i>
</div>

---

## 🕹️ **Controls**

| Action | Key |
|--------|-----|
| 🏃 Move left | `A` or `←` |
| 🏃 Move right | `D` or `→` |
| 🤜 Light attack | `J` |
| 💥 Heavy attack | `K` |
| 🛡️ Block | `Space` (hold) |
| 🌑 Eclipse mode | `E` (toggle during fight) |
| 📋 Menu navigation | `1` Play / `2` Highscore / `3` Guide |
| ✅ Confirm | `Enter` |
| ❌ Back / Exit | `Esc` |

---

## 🧩 **Game Features in Detail**

| Feature | Description |
|---------|-------------|
| **Dynamic Combat** | Light (fast, 15 dmg) / Heavy (slow, 35 dmg). Block reduces damage by 60% but drains stamina. Guard break leaves you vulnerable. |
| **Combo System** | Hitting within 1.5 seconds builds a combo counter. Highscore stores the best combo from a winning match. |
| **Eclipse Mode** | Press `E` to toggle. Enemy deals 1.8× damage and moves 30% faster. Visual indicator on screen. |
| **Enemy AI** | Finite state machine: IDLE → APPROACH → ATTACK → RETREAT → BLOCK. Random attack choice (70% light, 30% heavy). |
| **Story Prologue** | Timed text before the main menu – skip with `Enter`. |
| **Highscore** | Persistently saved to `highscores.dat` (binary file). |
| **Articulated Animation** | Limbs swing during walking and attacking. Weapon (knife) rotates with the right arm. |

---

## 🛠️ **Project Structure**

The code is split into multiple files for clarity and modularity.
AIUB_COMBAT/
├── Constants.h # Game constants & enums
├── Utils.h / .cpp # Drawing helpers (rect, text, health bar, delta time)
├── Fighter.h / .cpp # Fighter struct, combat logic, AI, limb drawing
├── Game.h / .cpp # Game state machine, story, menu, highscore, main loop
├── main.cpp # GLUT initialization & input callbacks
└── highscores.dat # Created at runtime (binary highscore storage)

text

---

## 🚀 **Compilation & Execution**

### Requirements

- **OpenGL** & **freeglut** installed
- C++11 compatible compiler (g++, MinGW, MSVC)

### Windows (MinGW / Code::Blocks)

```bash
g++ main.cpp Game.cpp Fighter.cpp Utils.cpp -o AIUB_COMBAT.exe -lfreeglut -lopengl32 -lglu32
./AIUB_COMBAT.exe
Linux
bash
# Remove '#include <windows.h>' from main.cpp first
g++ main.cpp Game.cpp Fighter.cpp Utils.cpp -o AIUB_COMBAT -lglut -lGL -lGLU
./AIUB_COMBAT
Code::Blocks Setup
Create an Empty Project.

Add all .cpp and .h files.

Go to Settings → Compiler → Linker settings.

Add libraries: freeglut, opengl32, glu32 (Windows) or glut, GL, GLU (Linux).

Build and run (F9).

🎨 Customising the Game
Replace the background with your own vertex data
Open Game.cpp → function renderGame() → replace the two drawRect() calls after glLoadIdentity() with your own glBegin(...) / glEnd(...) code.

Example (drawing a mountain):

cpp
glColor3f(0.4f, 0.3f, 0.2f);
glBegin(GL_TRIANGLES);
    glVertex2f(100, GROUND_Y);
    glVertex2f(300, GROUND_Y - 150);
    glVertex2f(500, GROUND_Y);
glEnd();
Replace the placeholder fighter with your own vertices
Open Fighter.cpp → function drawFighter(). The current version draws rectangles and lines. You can replace the body parts with your own polygon vertices using the fighter’s x, y, facing, animState to change posture.

📖 Game Story (as shown in prologue)
🌑 The Prologue: Fall of the Master
Once, I was a great, invincible warrior. I discovered the Gates of the Void. Driven by arrogance, I broke the seals. A wave of dark energy erupted – demons tore away my flesh and drained my soul. I became a living shadow… a faceless silhouette. Now I must hunt down the demons I freed:

🔥 Act I: The Burning Dojo – Defeat the ruthless assassin leader.

🌊 Act II: The Sunken City – Face a corrupted mystic master.

🏔️ Act III: The Frozen Peak – Overcome a tyrannical warlord.

🌌 Final Climax – The intergalactic conqueror who orchestrated your fall awaits.

👥 Credits
Faculty: [Your Professor’s Name]

Developers: [Your Name / Group Name]

Course: Computer Graphics (Semester 8)

Libraries: OpenGL, freeglut, standard C++

📜 License
This project is created for educational purposes. Feel free to use, modify, and learn from it.

<div align="center"> <strong>⚡ May your combos be high and your shadows never fade. ⚡</strong> </div> ```
