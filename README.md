# Operating Systems in C

A growing lab of classic operating-system programs written in C — CPU scheduling, memory allocation, page replacement, deadlock handling, synchronization and disk scheduling. Each program is self-contained, reads its input from the keyboard, and prints its result with averages/counts where relevant.

![Operating Systems programs — portfolio card](docs/card-screenshot.png)

## Programs Index

### CPU Scheduling (`cpu-scheduling/`)
| Program | Concept |
|---|---|
| `FCFS.c` | First-Come-First-Served (non-preemptive, arrival-aware) |
| `SJF.c` | Shortest Job First (non-preemptive) |
| `SRTF.c` | Shortest Remaining Time First (preemptive SJF) |
| `RoundRobin.c` | Round Robin with time quantum |
| `PriorityScheduling.c` | Priority scheduling (lower number = higher priority) |
| `HRRN.c` | Highest Response Ratio Next (anti-starvation) |

### Memory Management (`memory-management/`)
| Program | Concept |
|---|---|
| `FirstFit.c` | First fit allocation |
| `BestFit.c` | Best fit allocation |
| `WorstFit.c` | Worst fit allocation |

### Page Replacement (`page-replacement/`)
| Program | Concept |
|---|---|
| `FIFO.c` | First-In-First-Out replacement |
| `LRU.c` | Least Recently Used replacement |
| `Optimal.c` | Optimal (Belady) replacement — the benchmark |

### Deadlock (`deadlock/`)
| Program | Concept |
|---|---|
| `BankersAlgorithm.c` | Avoidance: safety check + resource-request handling |
| `DeadlockDetection.c` | Detection: work/finish algorithm |

### Synchronization (`synchronization/`)
| Program | Concept |
|---|---|
| `ProducerConsumer.c` | Bounded-buffer producer–consumer with C11 threads + mutex/condition variables |

### Disk Scheduling (`disk-scheduling/`)
| Program | Concept |
|---|---|
| `DiskScheduling.c` | FCFS, SCAN and C-SCAN with total head movement |

## Compile & Run

Any C compiler works (GCC/Clang). From the repo root:

```bash
# Example: FCFS
gcc cpu-scheduling/FCFS.c -o fcfs && ./fcfs

# Producer-Consumer needs threads support:
gcc -std=c11 synchronization/ProducerConsumer.c -o pc -pthread && ./pc
```

On Windows with MinGW-w64 GCC the same commands work (add `.exe` outputs as usual).

Every program prints prompts showing exactly what to type. For example, FCFS with the classic sample:

```
Enter number of processes: 3
P1 arrival time & burst time: 0 24
P2 arrival time & burst time: 0 3
P3 arrival time & burst time: 0 3
...
Average Waiting Time = 17.00
Average Turnaround Time = 27.00
```

## Concepts Covered

CPU scheduling & fairness · convoy effect · preemption · response ratio ·
dynamic partitioning & fragmentation · page faults/hits · Belady's anomaly
basics (FIFO vs LRU vs Optimal) · safe states & resource requesting ·
deadlock detection · mutual exclusion & condition variables ·
disk-arm scheduling (SCAN / C-SCAN).

## Author

**Atharva Suryawanshi** — BCA student & developer
Portfolio: https://atharva2565-glitch.github.io/code-with-atharva-portfolio/

## License

MIT — see [LICENSE](LICENSE).
