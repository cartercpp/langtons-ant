# Langton's Ant

A from-scratch implementation of Langton's Ant in modern C++.

Langton's Ant is a two-dimensional cellular automaton that produces complex emergent patterns from very simple rules.

## Rules

- On a **white** square → turn right, flip to black, move forward
- On a **black** square → turn left, flip to white, move forward

## Features

- 240 × 80 grid
- Toroidal wrapping
- Real-time Windows console visualization
- Starts slow, then accelerates

## Build

Open `LangtonsAnt.sln` in Visual Studio, or compile manually:

```bash
g++ -std=c++20 LangtonsAnt/main.cpp -o langtons_ant
```

Note: Uses Windows console APIs.

## Run

```bash
./langtons_ant
```

Press **Enter** to stop.
