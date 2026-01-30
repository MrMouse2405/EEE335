# EEE335 Assignment 1

## 1. What are the two main functions of an operating system?

### Resource Manager: 

Allocates the limited hardware resources among various programs and users. It decides who gets what, when, and for how long.
    
Handles tasks such as CPU Scheduling, Memory Management, Device Management

### Extended Machine (Abstraction):

Hides the complex, messy details of the hardware from the user and application programmers.

Provides abstraction, as in, users can use operating system apis instead of directly interacting with the hardware.


## 2. What is the difference between timesharing and multiprogramming systems?

Assuming a single core CPU, timesharing and multiprogramming systems use concurrency to increase system efficiency, but they are different in how they switch tasks.

Multiprogramming targets maximizing CPU utilization. The OS holds multiple programs at once, the CPU executes one program until that program is in a blocking state (I/O operation, waiting for kernel, etc). Instead of idling, the OS switches the CPU to the next program in the queue

Timesharing targets minimizing the response time, and allows multiple applications / users to interact with the system simultaneously.The CPU switches between processes very rapidly, giving each process a small slot of time The switching happens rapidly which creates the illusion that all programs are running at the exact same time.

## 3. There are several design goals in building an operating system, for example, resource utilization, timeliness, robustness, and so on. Give an example of two design goals that may contradict one another.

Two common design goals that constantly contradict each other are:
Resource Utilization (Efficiency and Throughput): 

### Focus: 
    Getting the absolute maximum work done per clock cycle.

### Trade-off: 
    High Latency

### Timeliness: 
    Focus: Low Latency and Predictability. Ensuring a task finishes within a specific time window.


### Examples:
	
#### Mainframes: Prioritizing Throughput
Use large scheduling quantums. By letting a process run for a long time without interruption, the OS minimizes the "tax" of context switching.
High Latency: system highly prioritizes batch processes, and will ignore keyboard input for few hundred milliseconds.

#### Real-Time Operating Systems (RTOS): Prioritizing Timeliness
The primary goal is Determinism and guaranteeing that a task finishes at an exact, predictable time.
Massive overhead: system is always prepared for context switching to a high priority process when an event is triggered. Utilization is sacrificed for safety.



Trade-off: 
    Overhead (CPU may sit idle and often switch tasks very often, processes slow down)

## 4. What is the difference between kernel and user mode? Explain how having two distinct modes aids in designing an operating system.


The distinction between Kernel mode and User mode is enforced by the CPU. This allows processes to run at kernel mode with high privilege, while user level applications / processes with low privilege.

This design decision provides more protection and robustness. By sandboxing user level applications, buggy or malicious processes cannot destroy the system or access unauthorized resources. 

Also, by forcing processes to use syscalls to request system resources, the OS can validate authorization before granting access to the process.

Furthermore, syscalls also act as a layer of abstraction (extended machine), user mode applications do not need to account for intricate details of hardware, they can use the OS level API to access resources.

This also allows for ‘fair scheduling’ of user mode processes. An application cannot ‘hog’ the CPU forever. Since the kernel runs at a higher privilege level, it can use a hardware timer to interrupt a user mode process and force a context switch. 

## 5. What is a trap instruction? Explain its use in operating systems.

Trap instruction is a special CPU instruction that intentionally triggers an exception, forcing the processor to switch from User Mode to Kernel Mode.

Most exceptions usually are accidents (such as diving by zero), however, a trap is a synchronous programmer exception.

When a user mode process executes a trap exception, the CPU saves the current state (registers, pc) of the process, and switches to Kernel Mode. The CPU then jumps to the Interrupt Vector Table and looks up the code for a specific exception handler and runs it. Then it will “Return from Trap”

Traps include system calls, software exceptions, and debugger breakpoints. 


### 6. Can the count = write(fd, buffer, nbytes); call return any value in count other than nbytes? If so, how?

Count represents the actual number of bytes successfully transferred from user-space buffer to kernel’s internal buffer. It can return (0 < count < nbytes) indicating a partial write, or -1 if the operation failed entirely due to an error. 

Count can be 0 if nothing was written, or some edge case might have occurred, assuming nbytes != 0.


### 7. To a programmer, a system call looks like any other call to a library procedure. Is it important that a programmer know which library procedures result in system calls? Under what circumstances and why?


Yes. While library calls (abs()) and system calls (read()) look identical in code, their cost and behavior are vastly different.

### Performance Cost (Context Switch Overhead)
A syscall involves a Trap instruction, which is performance heavy, and can slow down processes especially in HPC (high performance computing).

### Real Time Process/OS
Many syscall operations are blocking, the process / thread may be put in blocking state by the OS.

### Error Handling
A glibc call like strlen() will never fail unless memory is corrupted, however a syscall like write() will fail due to several factors.

### Auditing
Since syscalls are the only way a process in user mode can interact outside the ‘sandbox’, no amount of data can be leaked without eventually calling send() or write() systemcall. This can be used by anti-viruses to track malicious processes.

### 8. In modern computers, at least part of each interrupt handler is written in assembly language. Why? 

System level languages like C or Rust assume a clean environment where a stack is already set up and registers are freely available for use. Since the CPU doesn’t automatically save all registers when an interrupt hits, a small assembly wrapper called the entry stub pushes every single register onto the stack before high-level code starts. High level languages lack syntax / semantics to perform this crucial operation required during context switching.

Interrupt handling also requires privileged instructions which are not available in syntax of high level languages.

On the RTOS / HPC side, writing in assembly can also eliminate function prologue overhead, which can be vital for Timeliness. (Although compilers can inlining / LTO / PGO / use tail recursive optimization, in some cases, it’s not possible).


### 9. When execution control is transferred to/from the operating system, a kernel stack area separate from the stack of the interrupted process is generally used. Why?  

Switching to a dedicated Kernel stack is an important security and reliability measure. If the kernel attempted to use the user process’s stack, it would allow a buggy or malicious process to escape the sandbox and lead to crashing or compromising the whole system. 

Another issue is stack overflows, the kernel uses a pre-allocated stack, which provides it a clean workspace, to reliably run its operations, and allows it to gracefully kill user space processes that have reached overflowed stacks. 
Separate stack also prevents stack smashing attacks, since kernel stacks are typically small, and are located in kernel’s protected memory region, the hardware’s MMU can enforce strict permissions.

This also enables nice multi-threading. The kernel can switch between different processes’ kernel stacks in timesharing systems.

### 10. Consider a multithreaded web server offering database access to remote clients. If the only way to read from a file is the normal blocking-read system call, do you think user-level threads or kernel-level threads are being used for the web server? Why?


The kernel is blind to user-level threads, when a blocking call is made, it leads to ‘stop-the-world’ effect. Essentially the whole process, including its user-level threads, are put in a blocking state until the resource is available.

The multithreaded web server is likely using kernel level threads, where threads in thread pool A make blocking requests (and get put in blocking state) and become ready. Threads in thread pool B are processing requests / ready resources while threads in thread pool A are likely blocked.

This approach is similar to Apache HTTP server / Apache Tomcat. Another hybrid approach includes user-level threads and kernel-level threads, such as in Nginx / NodeJS. Where event loop user level threads are constantly processing requests in thread pool B, while resource worker threads are making blocking requests in thread pool A. 


### 11. What is the biggest advantage of implementing threads in user space? What is the biggest disadvantage?

The biggest disadvantage of implementing threads in user space is the fact that the kernel is blind to user-level threads. This means when a blocking request is made, the kernel will put the whole process and its user-level threads in a blocking state, and ‘stop the world’! Another one is that user-level threads typically implement concurrency; it can only achieve partial-parallelism if it is using a hybrid approach. (Worker kernel-level threads running multiple user-level threads, example: Rust Tokio Framework / Nginx). Another obvious one being complicated to implement.

The biggest advantage of implementing threads in user space is the fact the host process has full control over the lifecycle of threads. The host process can start / stop / suspend / recycle and schedule user level threads as it sees fit. However, the user process does not typically have full control over the lifecycle of kernel level threads, and it’s often complicated to perform lifecycle operations. 

Another advantage is that user-level threads are lightweight, while spawning kernel-level threads can be performance heavy due to context switching and requiring dedicated kernel stack space and management structures. It’s very expensive to spawn 1000s of kernel-level threads, but it is very cheap to spawn often millions of user-level threads (goroutines, beam vm, asyncio, nodejs).