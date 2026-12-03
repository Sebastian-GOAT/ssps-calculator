# SSPŠ Calculator

This is our calculator school project for our electrical engineering class (written in C++, Arm Assambly and C).

## Commits

1. Work on your own branch. Don't push directly to main - push to your own branch, open a Pull-Request later.
2. Use conventional commits, for example:

- `feat: add expression parser`
- `fix: correct gpio pin definitions`
- `docs: change naming convention`
- `chore: fix typo`

## Folder structure

1. Use PascalCase for naming files inside `src/`, each `.cpp` file should have its own `.hpp` file.
2. Use PascalCase for naming methods in classes.
3. Put `#pragma once` on top of every `.hpp` file instead of using the old `#ifndef #define ...`
4. Because this is a relatively small project, we can keep the structure simple but clean:

> Note: The following showcase is just an example folder structure, you do not have to follow it exactly as it is.

```
SSPSCalculator/
│
├── src/
│   ├── main.cpp
│   ├── Config.hpp
│   ├── Parser/
|   │   ├── Parser.hpp
|   │   ├── Parser.cpp
│   ├── Input/
|   │   ├── Input.hpp
|   │   ├── Input.cpp
│   ├── Display/
|   │   ├── Display.hpp
|   └── └── Display.cpp
|
├── platformio.ini
├── .gitignore
└── README.md
```
