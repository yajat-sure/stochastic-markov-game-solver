# Two-Player Zero-Sum Stochastic (Markov) Game Solver

A self-directed study and C++ implementation of **finite-horizon, discounted, two-player zero-sum stochastic (Markov) games**, built from first principles starting from Linear Programming duality, Markov chains, and Dynamic Programming.

---

## Theory & Core Idea

This project connects four core mathematical ideas into an interactive solver:

1. **LP Strong Duality → Von Neumann Minimax Theorem**
   For any one-shot $m \times n$ zero-sum payoff matrix $Q$, Player 1's optimal mixed strategy $x \in \Delta_m$ and game value $w = w^+ - w^-$ solve:

   $$\max_{x \ge 0,\; w^+, w^- \ge 0} (w^+ - w^-) \quad \text{s.t.} \quad \sum_{i=0}^{m-1} x_i Q_{ij} \ge w^+ - w^- \;\; \forall j, \quad \sum_{i=0}^{m-1} x_i = 1$$

   Player 2's optimal mixed strategy $y \in \Delta_n$ is obtained directly from the LP dual.

2. **Dynamic Programming / Shapley Backward Induction**
   For a finite-horizon Markov game with states $S$, transition probabilities $P(s' \mid s, a_1, a_2)$, rewards $R(s, s', a_1, a_2)$, and discount factor $\gamma \in [0, 1]$, the value-to-go $V_t(s)$ with $t$ stages remaining satisfies ($V_0(s) = 0$):

   $$Q_t(s, a_1, a_2) = \sum_{s' \in S} P(s' \mid s, a_1, a_2)\Big(R(s, s', a_1, a_2) + \gamma V_{t-1}(s')\Big)$$

   $$V_t(s) = \max_{x \in \Delta(A_1(s))} \min_{y \in \Delta(A_2(s))} x^T Q_t(s) y$$

   Each `(state, remaining_stages)` subproblem reduces to a one-shot zero-sum matrix game solved via Simplex, with memoization across states and stages.

---

## Repository Structure

```text
.
├── Implementing_strategies/
│   ├── solving_two_player_stochastic_finite_games.cpp   # Core finite-horizon 2-player Markov game solver (custom interactive input)
│   ├── some_specific_two_player_games.cpp               # Interactive solver with 8 built-in labeled game templates + custom mode
│   ├── Soln_to_General_two_player_Zero_sum_games.cpp    # One-shot m×n two-player zero-sum game solver via primal/dual LPs
│   └── mincostofpathinclique.cpp                        # Time-dependent shortest path DP on a complete graph
│
└── Learnings/
    ├── Sigma_planes_in_duality.txt                      # Mechanics / hyperplane intuition for strong LP duality
    ├── Duality_and_konigs.txt                           # LP duality formulation of König's theorem (bipartite graphs)
    ├── Understanging_appl_nash_mix_and_pure.txt         # Pure & mixed Nash equilibria + minimax theorem via LP duality
    ├── Solving_tm_power.txt                             # Computing Markov chain matrix powers (WP^k & Cayley–Hamilton)
    ├── Sigma_thrms_markov_study.txt                     # Stationary distributions, return times (1/π_i), doubly stochastic & graph walks
    ├── Gen_2player_markov.txt                           # Extending zero-sum LP solvers to state- and time-dependent games
    ├── Final_finite_stochastic_solver.txt               # Formal problem statement & backward-induction reduction
    ├── Final_Solving_one_step_stochastic.txt            # Notes placeholder for n > 2 one-step Nash solver (WIP)
    ├── Bellman_eqn_basicdp.png                          # Reference: infinite-horizon discounted Bellman equation
    └── LQP problems.png                                 # Reference: discrete-time LQR Riccati equation
```

---

## Built-In Game Templates

`some_specific_two_player_games.cpp` wraps the core solver with **8 ready-to-play templates** (plus a `0. Custom Game` manual input mode), labeled states/actions, and a printed payoff/transition guide on load:

| # | Template | States | Actions (P1 × P2) | Default Stages | Default $\gamma$ |
| :-: | :--- | :-: | :--- | :-: | :-: |
| `0` | **Custom Game** | Any | User-defined | Custom | Custom |
| `1` | **Matching Pennies** | 1 | `2 × 2` | 3 | `0.9` |
| `2` | **Rock-Paper-Scissors** | 1 | `3 × 3` | 2 | `1.0` |
| `3` | **Asymmetric 1×3 (All-Negative)** | 1 | `1 × 3` | 2 | `0.8` |
| `4` | **Asymmetric 3×1 (All-Negative)** | 1 | `3 × 1` | 2 | `0.8` |
| `5` | **Degenerate Duplicate Rows/Cols** | 1 | `3 × 3` | 2 | `0.5` |
| `6` | **Constant 1×1 Game** | 1 | `1 × 1` | 3 | `0.5` |
| `7` | **2-State Stochastic Markov Game** | 2 | `2 × 2`, `2 × 2` | 4 | `0.9` |
| `8` | **3-State Asymmetric Stochastic Game** | 3 | `2 × 3`, `3 × 2`, `2 × 2` | 4 | `0.8` |

---

## Prerequisites & Compilation

### Requirements
* A C++17 (or newer) compiler (`g++` with `<bits/stdc++.h>`)
* **[KACTL `Simplex.h`](https://github.com/kth-competitive-programming/kactl/blob/main/content/numerical/Simplex.h)** available on your include path as `<kactl/Simplex.h>` (along with KACTL's standard `vi`, `rep`, and `sz` definitions)

### Build Commands

```bash
# Interactive solver with built-in labeled game templates
g++ -std=c++17 -O2 -I/path/to/kactl_include \
  Implementing_strategies/some_specific_two_player_games.cpp \
  -o game_templates_solver

# Core finite-horizon 2-player stochastic game solver (manual input)
g++ -std=c++17 -O2 -I/path/to/kactl_include \
  Implementing_strategies/solving_two_player_stochastic_finite_games.cpp \
  -o stochastic_solver

# One-shot two-player zero-sum matrix game solver
g++ -std=c++17 -O2 -I/path/to/kactl_include \
  Implementing_strategies/Soln_to_General_two_player_Zero_sum_games.cpp \
  -o zero_sum_solver

# Time-dependent shortest path DP (no external dependencies)
g++ -std=c++17 -O2 \
  Implementing_strategies/mincostofpathinclique.cpp \
  -o clique_dp
```

---

## Example Usage

Running `./game_templates_solver` and selecting **Template `7` (2-State Stochastic Markov Game)** with default settings (`4` stages, $\gamma = 0.9$):

```text
Choose a game template (or 0 for custom manual input):
0. Custom Game (manual input)
1. Matching Pennies - Classic 2x2 zero-sum game: P1 wins +1 on match, loses -1 on mismatch
...
7. 2-State Stochastic Markov Game - 2 states (Low Stakes / High Stakes), 2x2 actions with probabilistic state transitions
8. 3-State Asymmetric Stochastic Game - 3 states (Opening 2x3, Midgame 3x2, Endgame 2x2) with probabilistic transitions
Enter choice (0-8): 7

========================================
TEMPLATE: 2-State Stochastic Markov Game
Summary : 2 states (Low Stakes / High Stakes), 2x2 actions with probabilistic state transitions
----------------------------------------
State 0: Low Stakes
  Player 1 actions: 0=Conservative, 1=Aggressive
  Player 2 actions: 0=Defend, 1=Counter
  Transitions & rewards to Player 1 from State 0:
    (P1:0 Conservative, P2:0 Defend) -> State 0 (Low Stakes): prob=0.8, rew=1 | State 1 (High Stakes): prob=0.2, rew=2
    ...
========================================

Use default stages (4) and discount (0.9)? (1 = Yes, 0 = Custom): 1
Now let us Play Our game Optimally

--- Stages remaining: 4 ---
States: [0: Low Stakes]  [1: High Stakes]
Give Index of current state (0-1): 0

State 0 (Low Stakes) -> Expected winning of player 1 under optimal play: 2.37961
  Player 1 uses probability 0.41469 to action 0 (Conservative)
  Player 1 uses probability 0.58531 to action 1 (Aggressive)
  Player 2 uses probability 0.637039 to action 0 (Defend)
  Player 2 uses probability 0.362961 to action 1 (Counter)
```

---

## References

1. **MIT OpenCourseWare – 18.200: Principles of Discrete Applied Mathematics (2024)** — Lectures 12, 13 and 14. [Course Website](https://ocw.mit.edu/courses/18-200-principles-of-discrete-applied-mathematics-spring-2024/)

2. **Prashanth L. A. – Lectures on Reinforcement Learning Theory (IIT Madras)** — All three chapters. [Online Notes](https://www.cse.iitm.ac.in/~prashla/notes/rlbook/index.html)

3. **Richard Weber – Markov Chains (University of Cambridge, 2011).** [Lecture Notes (PDF)](https://www.dpmms.cam.ac.uk/~rrw1/markov/M.pdf)

4. **ChatGPT** — Occasionally consulted for definitions and conceptual clarifications.
