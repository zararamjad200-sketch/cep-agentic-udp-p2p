# C++17 UDP P2P File-Sharing Project (CEP)

## Overview
A peer-to-peer (P2P) file-sharing and messaging application built in **C++17** using **UDP** sockets, developed and tested on **Ubuntu (WSL)** via the command line.

## Repository Structure
- `src/` — C++17 source implementation (peer logic, UDP networking, file/message handling)
- `include/` — Header files and protocol/data definitions
- `data_p1/`, `data_p2/`, `data_p3/` — Peer test/shared data directories
- `.gitignore` — Excludes build artifacts, binaries, and temporary files

## Agile / Scrum & SDLC Tracking
- Managed in Jira under the **CEP Agentic UDP P2P** Scrum space (`CAUP Sprint 1`–`CAUP Sprint 4`, backlog items `PB-01`–`PB-08`).
- Follows core SDLC phases (planning/requirements, design, implementation, command-line testing, and wrap-up).
- Agentic/LLM extensions were marked optional for this CEP wrap-up, keeping focus on core UDP P2P functionality and Scrum tracking.

## How to Run (Ubuntu CLI)
Build and run peers from the Ubuntu terminal according to the project build/run commands (e.g., compiling sources in `src/` with `include/` and launching peer instances with their respective ports/data directories).
