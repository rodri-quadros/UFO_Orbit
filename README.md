# Escudo do Flamengo – OpenGL

Aplicação em **C** com **OpenGL** e **FreeGLUT** que desenha o escudo do Flamengo em 2D.  
O escudo gira no próprio eixo e realiza **translação em órbita elíptica** em torno de um ponto invisível.

---

## 🖥️ Requisitos
- Compilador C (gcc, clang ou equivalente)
- OpenGL (GL, GLU)
- FreeGLUT

---

## ⚙️ Instalação e Execução

### Linux / Windows / macOS

**Linux (Ubuntu/Debian/Fedora/Arch)**
```bash
# Ubuntu/Debian
sudo apt-get update
sudo apt-get install -y build-essential freeglut3-dev libglu1-mesa-dev
# Fedora
sudo dnf install gcc freeglut-devel mesa-libGLU-devel
# Arch/Manjaro
sudo pacman -S base-devel freeglut glu
# Compilação e execução
gcc flamengo_orbita.c -o flamengo_orbita -lglut -lGLU -lGL -lm
./flamengo_orbita
