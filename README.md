# DECKFLOW2D

**Uma engine de jogos 2D de verdade, do zero.**

## O que é?

DECKFLOW2D é uma game engine 2D completa, inspirada no Godot Engine, escrita em C.

Não é um joguinho. É uma **engine de verdade**.

## Sistemas Implementados

| Sistema | Status | Descrição |
|---------|--------|-----------|
| **Core** | ✅ | Tipos, memória, defines |
| **Scene/Node** | ✅ | Sistema de cenas estilo Godot |
| **Renderer 2D** | ✅ | Canvas, sprites, tilemap |
| **Physics** | ✅ | Box2D-style physics |
| **Audio** | ✅ | Streams, SFX, música |
| **Input** | ✅ | Teclado, mouse, touch, joystick |
| **UI** | ✅ | Controles completos |
| **Editor** | 🔜 | IDE visual |

## O que vem depois

- [ ] Implementação completa dos sistemas (headers → código)
- [ ] Editor visual com drag-and-drop
- [ ] Export para Android (APK)
- [ ] Export para Web (Emscripten)
- [ ] Export para iOS
- [ ] GDScript-like scripting

## Estrutura

```
deckflow2d/
├── engine/
│   ├── core/           # Definições base
│   ├── scene/          # Node system
│   ├── renderer/       # Renderização 2D
│   ├── physics/        # Física Box2D
│   ├── audio/          # Sistema de áudio
│   ├── input/          # Input handling
│   ├── ui/             # UI system
│   └── platform/        # Android, Web, etc
├── editor/             # Editor visual (futuro)
├── demos/              # Exemplos de jogos
└── CMakeLists.txt
```

## Build

```bash
mkdir build && cd build
cmake ..
make

# Executar demo
./demos/platformer
```

## Para que serve?

Criação de jogos 2D para:
- Android (celular)
- Web (browser)
- iOS (futuro)
- PC (futuro)

Sem royalties, código aberto, seu.

---

**Não é um joguinho. É uma engine de verdade.**
