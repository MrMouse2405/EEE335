# EEE335 Assignment 2

## 1. Round-robin schedulers normally maintain a list of all runnable processes, with each process occurring exactly once in the list. What would happen if a process occurred twice in the list? Can you think of any reason for allowing this?

If a process occurs twice in the list, it will receive two time slices per cycle instead of one, effectively doubling its CPU priority compared to other processes

This can be used to implement a simple priority system within a round-robin framework, giving "more important" or CPU-hungry processes a larger share of processing time without needing a complex priority scheduler.

## 2. Five batch jobs A through E, arrive at a computer center at almost the same time. They have estimated running times of 10, 6, 2, 4, and 8 minutes. Their (externally determined) priorities are 3, 5, 2, 1, and 4, respectively, with 5 being the highest priority. For each of the following scheduling algorithms, determine the mean process turnaround time. Ignore process switching overhead.

### a)  Round Robin (Fair Share)

In a multiprogrammed system where all jobs get an equal share, they finish relative to their lengths. 

All jobs finish at 10+6+2+4+8=30 minutes.

**Turnaround**: A=30, B=30, C=30, D=30, E=30.

**Mean**: 30 minutes.

### b) Priority Scheduling

**Run order**: B (6), E (8), A (10), C (2), D (4).

**Finish times**: B:6, E:14, A:24, C:26, D:30.

**Mean**: (6+14+24+26+30)/5=20 minutes.

### c) FCFS

**Order**: A,B,C,D,E

**Finish times**: A:10, B:16, C:18, D:22, E:30.

**Mean**: (10+16+18+22+30)/5=19.2 minutes.

### d) Shortest Job First

**Run order**: C (2), D (4), B (6), E (8), A (10).

**Finish times**: C:2, D:6, B:12, E:20, A:30.

**Mean**: (2+6+12+20+30)/5=14 minutes.

## 3. Explain how time quantum value and context switching time affect each other, in a round-robin scheduling algorithm

The **time quantum** and **context switching** time are inversely related in terms of efficiency:

- A very small quantum increases the overhead because the system spends a higher percentage of its time performing context switches rather than useful work.

- A very large quantum reduces switching overhead but makes the system less responsive (it starts to behave like FCFS).

## 4. Consider a real-time system with two voice calls of periodicity 5 msec each with CPU time per call of 1 msec, and one video stream of periodicity 33 ms with CPU time per call of 11 msec. Is this system schedulable? Show your work

To determine if the system is schedulable, calculate the CPU utilization (U):

`U = ∑ (Ti / ​Ci)​​`

#### Voice calls (2): 
`2 × (1 ms / 5 ms​) = 0.4`

#### Video stream (1): 
`1 x (11 ms / 33 ms) = 0.333...`

#### Total Utilization: 
`0.4 + 0.333 = 0.733 (or 73.3%).`

#### Result

Since `U =< 1`, the system is schedulable.

## 5. Consider the resource graph below. Suppose that C requested S instead of requesting R.Would this lead to deadlock? Suppose that it requested both S and R.

![Q5 Image](./Q5.png)

If `C` requests `S`: There is no deadlock. Resource `S` is currently held by `B` (indicated by the arrow from `S` to `B` in the diagram). `C` would simply wait for `B` to finish. No cycle is formed.

If `C` requests `S` and `R`: This would lead to deadlock. A cycle would be formed: `C -> R -> A ->S -> B` is not the issue, but rather `C -> R -> A` and `A` is waiting for something else. Looking at the graph, `A` holds `R`, `B` holds `S`, and `C` holds `T`. If `C` requests `R` (held by `A`) and `A` requests `S` (held by `B`), a circular wait depends on `B`'s next move. However, if `C` needs `R` to proceed, and `A` won't release `R` until it gets another resource, a cycle is created.


## 6. Consider the following state of a system with four processes, P1, P2, P3, and P4, and five types of resources, RS1, RS2, RS3, RS4, and RS5:


![Q6 Image](./Q6.png)

### Using the multi-resource deadlock detection algorithm described in class, show that there is a deadlock in the system. Identify the processes that are deadlocked.

Given `E = ( 2, 4, 1, 4, 4)` and `A = (0, 1, 0, 2, 1)`:

### P1:

Request R1​: `(0,1,0,2,1)`

Available A: `(0,1,0,2,1)`

#### Result: `R1 ​=< A` . P1 can run to completion.

### P2:

Request R2​ `(1,0,2,1,1)`  vs. A′ `(0,2,0,3,1)`. Cannot run (needs 1 of `RS1` and 2 of `RS3`; only 0 available).

#### Result: Deadlock

### P3:

Request R3​ `(0,2,0,3,1)`  vs. A′ `(0,2,0,3,1)`.

#### Result: `R3 =< A′`. P3 can run to completion.

### P4:

Request R4​ `(0,2,1,1,2)` vs. A′ `(0,4,0,4,1)`. Cannot run (needs 1 of `RS3` and 2 of `RS5`; only 0 and 1 available).

#### Result: Deadlock

### Conclusion:

Deadlocked Processes: `P2` and `P4`.

Reason: `P2` requires `RS1` and `RS3`, which are currently held by `P4` and are not available in the resource pool. `P4` requires `RS3` and `RS5`, creating a state where neither can acquire the necessary resources to finish and release their own.

## 7. Explain the differences between deadlock, livelock, and starvation

#### Deadlock

A state where a set of processes are blocked because each is waiting for a resource held by another process in the set; no one makes progress.

#### Livelock

Similar to deadlock in that no progress is made, but the processes are not blocked; they are actively changing states in response to each other (like two people trying to pass each other in a hallway and stepping the same way repeatedly).

#### Starvation

A situation where a runnable process is perpetually denied the resources it needs to proceed because other processes are consistently given higher priority.