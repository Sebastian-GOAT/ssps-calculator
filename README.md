# SSPŠ Calculator

This is our calculator school project for our electrical engineering class (written in C++).

## Folder structure

1. Use CamelCase for naming files inside `src/`, each `.cpp` file should have its own `.h` file.
2. Put `#pragma once` on top of every `.h` file instead of using the old `#ifndef #define ...`
3. Because this is a relatively small project, we can keep the structure simple but clean:

> Note: The following showcase is just an example folder structure, you do not have to follow it exactly as it is.

```
SSPSCalculator/
│
├── SSPSCalculator.ino
│
├── src/
│   ├── Calculator.h
│   ├── Calculator.cpp
│   ├── Parser.h
│   ├── Parser.cpp
│   ├── Input.h
│   ├── Input.cpp
│   ├── Display.h
│   └── Display.cpp
|
├── .gitignore
└── README.md
```

## Commits

Use conventional commits, for example:

- `feat: add expression parser`
- `fix: correct gpio pin definitions`
- `docs: change naming convention`
- `chore: fix typo`