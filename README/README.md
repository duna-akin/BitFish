# BitFish

A text-based adventure game built in C, where you traverse rooms, collect fish, and release them into a pond.  
This project demonstrates **bit manipulation**, **graph traversal**, and **modular program design**.

## Overview

In this game, the player begins in a starting room (room 0) and moves through a directed graph of 8 rooms.  
Your objective is to find four uniquely named fish (**one, two, red, blue**) and release them into the pond.  

Each room is represented by an `unsigned short` encoded with adjacency, room number, fish presence, and pond information.

![room configuration](./room.png)

## Features

- Explore a **directed graph** of interconnected rooms.  
- Pick up and drop fish while moving from room to room.  
- Graph and room data stored compactly using **bitwise encoding**.  
- Two execution modes:
  - **Default**: Uses hardcoded room values.
  - **File Input**: Load room configuration from a file. (`rooms.txt` provided as example)
- Modular architecture with well-defined responsibilities across multiple C source files.  

## Installation & Compilation

Requirements:  

- GCC (or any standard C compiler)  
- make
