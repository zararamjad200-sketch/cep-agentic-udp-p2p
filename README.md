# C++17 UDP P2P File-Sharing Project (CEP)

![C++17 CI](https://github.com/zararamjad200-sketch/cep-agentic-udp-p2p/actions/workflows/ci.yml/badge.svg)

## Overview
A decentralized peer-to-peer (P2P) file-sharing and group chat application built in **C++17** using non-blocking **UDP sockets**, developed and tested on Ubuntu (WSL) via the command line. Every node operates symmetrically with automatic peer discovery, ACK-based reliable group chat, 8 KB chunked transfers with FNV-1a checksums, and replica failover.

## Team
* **Muhammad Zarar (533990)** — Sprints 3–4 Lead (`PR #2`, release `v1.1-se-cep`)
* **Muhammad Tahir (519657)** — Sprints 1–2 Lead (`PR #1`)

## Repository Structure
* `src/` — C++17 source implementation (peer discovery, chat, file/download, fault handling, engine loop)
* `include/` — Header files and protocol/data definitions
* `docs/` — SRS v1.1, SDA + 19 UML diagrams
* `data_p1/`, `data_p2/`, `data_p3/` — Peer test/shared data directories
* `.github/workflows/ci.yml` — Automated GitHub Actions C++17 build verification (CI)
* `.gitignore` — Excludes build artifacts, binaries, and temporary files

## Agile / Scrum, Agentic SDLC & Tracking
* **Jira Board (`CAUP`):** Tracks Sprint 1–4 deliverables (`CAUP-3` to `CAUP-9`, marked **Done**).
* **PR Ownership:** `PR #1` (`sprint-1-2-tahir`) covers UDP baseline, mesh discovery, and reliable chat; `PR #2` (`sprint-3-4-zarar`) covers chunking, failover, and documentation.
* **Release Snapshot:** Tagged at `v1.1-se-cep`.
* **Automated SDLC & Engineering Workflow:** Automated build verification is configured via GitHub Actions CI (`.github/workflows/ci.yml`), alongside structured Jira tracking, PR reviews, and requirements-to-code traceability. The runtime `p2p_peer` engine is intentionally deterministic in C++17 UDP for reliability, checksum integrity, and stable live demonstration.

## Build & Run (Ubuntu / WSL CLI)

### 1. Compile
```bash
g++ -std=c++17 -Wall -Wextra -pthread src/*.cpp -Iinclude -o p2p_peer
