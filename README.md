# **HOW TO USE**

**Requisitos:** `gcc` (ou `clang`), `make`, terminal com suporte a ASCII

**No bash execute esses tres comandos apos clonar o repositorio na maquina:**

```bash
cmake -S . -B build
cmake --build build
./build/tower_defense_gui
```

**Caso queria jogar pelo terminal, use:**

```bash
cmake -S . -B build
cmake --build build
./build/tower_defense
```