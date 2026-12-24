# Repository Standards & Git Workflow

This document outlines the directory structure, naming conventions, and Git branching strategy maintained in this repository.

---

## 1. Directory & File Naming Conventions

- **Lowercase Standard:** All directory and source file names use `lowercase` (`kebab-case`) for cross-platform compatibility across Windows, Linux, and macOS.
- **Zero-Padded Numbering:** Problem folders inside platform directories follow zero-padded numbering (where applicable) for clean chronological sorting:
  - `leetcode/0319-bulb-switcher/`
  - `geeksforgeeks/2026-12-24-equilibrium-point/`
  - `codeforces/1900a-cover-in-water/`
- **Self-Contained Folders:** Each problem folder includes:
  - `README.md` — Problem description, constraints, intuition, time/space complexity, and personal notes.
  - `solution.cpp` — Clean C++ implementation (or `01-brute-force.cpp`, `02-optimal.cpp` for multi-approach solutions).

---

## 2. Git Branching & PR Strategy

To keep the commit history clean while maintaining meaningful Pull Requests and live daily contributions:

| Workflow Type | Target Branch | Merge Strategy |
| :--- | :--- | :--- |
| **Daily POTD & Random Practice** | Direct push to `main` | Immediate contribution tracking without branch bloat |
| **Live Contests & Upsolving** | `contest/<platform>-<round>` | Open Issue -> PR -> Merge commit upon upsolve completion |
| **DSA Sheets / Topic Modules** | `sheet/<sheet>-<topic>` | Open Issue -> PR -> Merge commit upon module completion |

> **Important Git Rules:**
> - **Merge Rule:** Always use **Create a merge commit** (avoid squash merges) to preserve individual daily commit timestamps on the contribution graph.
> - **Branch Hygiene:** Delete both remote and local feature branches immediately after merging.

---

## 3. Commit Message Convention

Follow [Conventional Commits](https://conventionalcommits.org) for a readable commit history:

- `feat(leetcode): solve 0319-bulb-switcher`
- `feat(gfg): solve 2026-12-24 potd`
- `docs: update repository workflow and readme`
- `refactor(cf): optimize 1900a solution`
---

## 4. Problem Documentation Template

Every problem directory contains a `README.md` structured as follows for quick revision and readability:

```markdown
# 0000. Problem Name

- **Platform:** LeetCode / GeeksforGeeks / Codeforces / AlgoMaster
- **Difficulty:** Easy / Medium / Hard
- **Problem Link:** <https://...>
- **Submission Link:** <https://...>
- **Solved On:** YYYY-MM-DD

---

## Problem Statement
Brief problem description, examples, and constraints.

---

## Approaches

### Approach 1: Optimal (`solution.cpp`)
- **Intuition:** Core logic and key observations.
- **Steps:**
  1. Step one.
  2. Step two.
- **Time Complexity:** `O(N)`
- **Space Complexity:** `O(1)`

```cpp
// C++ implementation
```

---

## Notes
- Edge cases, constraint hints, and revision takeaways.

