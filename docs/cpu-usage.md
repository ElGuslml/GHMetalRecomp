# CPU usage: five cores at 100 %

**Status: fixed (2026-10-24).** Measured with 1280x720 in a window: the main menu went from 5 cores to 0.3, a song in
Quickplay uses about 1.2, at 60 FPS; songs played without stutter.

## Symptom

With the game open the processor works hard and gets hot (70-75 °C), even in the menus: five of its cores are busy
all the time.

## Cause

Several of the game's threads wait by checking a condition again and again. On the Xbox 360 each of those threads
had a hardware thread of its own, so the checking cost nothing else; on a PC each one keeps a core at 100 %:

- the three threads of the game's job system, while they have no job;
- the main thread, at the start of each frame and while it waits for the render thread to finish one;
- the render thread, while it waits for the screen's vertical blank before showing a frame.

## Fix

`src/thread_waits.cpp` with five `[[midasm_hook]]`s in `ghmetallica_functions.toml`, one in each waiting loop. The
game's code is unchanged: a wait first checks for 100 µs as before (short waits are not slowed down), and then the
thread sleeps 200 µs between checks. The settings `ghmetallica_wait_spin_us` and `ghmetallica_wait_sleep_us` set
those times.

## Songs: smarter waits (2026-10-24, later)

A song still used about 1.4 cores. The waiting threads slept, but in slices of 200 µs: each one woke thousands of
times a second, and each wake costs the kernel a timer and a context switch (the waiting threads spent more time in
the kernel than in the game). And the main thread, waiting for the job system's workers to finish a group of its
jobs, checked the queue again and again under the queue's lock, the lock the workers need to finish them; the
slower the workers woke, the longer it spun (with 1 ms slices the main thread reached 92 % of a core). So:

- a worker with an empty queue blocks on the event the game pulses when it queues a job: it wakes as soon as a job
  comes, and otherwise once a millisecond;
- the main thread waiting for its jobs watches their count between its passes, without the lock;
- the render thread sleeps in one go until shortly before the vertical blank it waits for (one comes every 1/60 s,
  or at the higher rate of [frame-rate.md](frame-rate.md); the first version assumed 1/60 s and held 120 at 67 FPS),
  then blocks on an event the game's vertical blank and swap callbacks set (since 2026-11-04, for G-Sync: see
  [vsync.md](vsync.md); it wakes within microseconds of the counter's advance instead of a slice).

Measured in the career's first song (1280x720 window, NativeXRenderer, the same build with and without): 1.42 →
1.11 cores, the main thread 43 % → 13 % of a core; frame pacing unchanged (16.67 ms on average, the same longest
frames). Menus unchanged (about 0.4). `ghmetallica_wait_smart = false` goes back to the slices. Gustavo played
with it: no stutter, the songs in sync.

Left for later:
- **The job workers**, still about 10 % of a core each in a song. They now block on the job event 75 % of the time;
  the rest is each wake's own cost: the game's WaitForSingleObject(event, 0) after the wait (in the SDK a
  SwitchToThread and the object table's lock), and the queue's critical section, contended. If the event wakes all
  three workers for each job, one waiting worker would be enough (it did; both fixed on 2026-11-08, below).
- **The main thread's waits for the render thread** (sub_822E4588, sub_822E0C10) still sleep in slices: about 20 % of
  a core at 120 FPS, half of it in the kernel.

## Songs at 120 FPS: the D3D library's waits for the GPU, NativeXRenderer's thread (2026-10-25)

At 120 FPS (see [frame-rate.md](frame-rate.md)) a song took 2.06 cores (NativeXRenderer, 1280x720 window, the career's
first song):
- **The render thread spun in its D3D library's waits for the GPU**, half its time (47 % of its samples in
  `sub_821C5A48`, the check each of the library's six wait loops calls), as Kameo's, GRAW's and POTCAWE's did; at 60
  FPS it rarely waited there. The check now spins briefly and then sleeps in slices like the loops above
  (`GHMetallicaGpuWaitHook`, [`src/thread_waits.cpp`](../src/thread_waits.cpp)): the render thread 29 % → 18 % of a
  core.
- **NativeXRenderer's thread** took 4.8 ms of CPU per frame (56 % of a core at 120 FPS), over half of it protecting
  again every frame the guest memory the game rewrites every frame, hashing pages requested again unchanged, and
  waiting for the lock the game's faults on those pages held. NativeXRenderer's D97 compares those pages by hash
  instead of watching them: 2.9 ms per frame.

Together: 2.06 → 1.65 cores at 120 FPS, 1.17 → 0.90 at 60. Turned off with `ghmetallica_wait_sleep_us = 0` (all the
waits) and `native_x_renderer_unwatch_rewritten = false`.

## Songs at 3440x1440 and 160 FPS: NativeXRenderer's presentation (2026-10-25)

At 3440x1440 in a borderless window and 160 FPS, NativeXRenderer's thread spent 2-3.5 ms of every frame asking the
swap chain for its next image: NVIDIA's Vulkan driver spins until the display's next refresh frees one. NativeXRenderer's
DiligentCore patch `0007` (its decision D99) asks for the image only when the frame is composed, and waits for it
asleep: a song 2.17 → 1.68 cores, NativeXRenderer's thread 0.78 → 0.39 cores, the frame pacing slightly better. In a
1280x720 window nothing changes (the image was free at once there). It has no switch: it is part of NativeXRenderer.

## Songs at 160 FPS: the job queue's lock (2026-11-08)

A trace of a song (Windows Performance Recorder, context switches with their stacks) showed every thread of the game
on the processor's performance cores and running within 5 µs of being woken (99 % within 26 µs): nothing to gain from
affinities or priorities. What it did show: the main thread and the three job workers slept and woke each other about
78,000 times a second, 95 % of the time on one lock, the job queue's critical section (0x82A8D960: the main thread
adds jobs under it, `sub_822BB5A0`; the workers take them, `sub_82425D30`). The game creates it with no spin count,
so the SDK's `RtlEnterCriticalSection`, as the console's kernel, puts a thread that finds it taken to sleep at once,
and hands the lock to that sleeper at its release: for the ~5 µs the sleeper takes to wake the lock is nobody's, and
whoever comes next sleeps too.

SDK change 75, `critical_section_spin_us` (20 here, set in `src/startup.cpp`): a thread watches the lock for up to
20 µs before it sleeps, and takes it as soon as it is free. In one song, switching it every 6 seconds: the process's
context switches 92,000 → 31,300 a second (the workers 21,500 → 4,900 each, the main thread 12,500 → 1,700), 1.84 →
1.66 cores (the main thread 30.5 → 26.1 % of a core, each worker 19.2 → 15.5 %). 5 and 50 µs gave the same switches as
20: the lock is free again within 5 µs. Turned off with `critical_section_spin_us = 0`. It does not make the processor
draw more power: in another song, with the package's power read every second (Intel's RAPL counter), 68.8 W without
the spin and 66.6 W with it.

The same trace showed the job workers waking for nothing: the game pulses its job event (`NtPulseEvent`) once for each
job it queues, and the event is a manual-reset one, so each pulse woke all three waiting workers; they saw the queue not
empty, ran for its lock, and two of them found the job taken and slept again. `ghmetallica_job_wake_one` (on, with
`ghmetallica_wait_smart`): the pulse is skipped and one waiting worker is woken instead, through an auto-reset event of
our own. In one song, switching it every 6 seconds: each worker 5,300 → 3,400 wakes a second and 18.8 → 16.3 % of a
core, the process 32,900 → 26,900 switches a second, 1.98 → 1.84 cores (NativeXRenderer's thread, which this does not
touch, varied by ±4 % of a core between windows). Turned off with `ghmetallica_job_wake_one = false`.

## NativeXRenderer: the command processor's idle work (2026-11-08)

With NativeXRenderer the SDK's command processor still reads the game's GPU command stream, for its synchronization
(fences, interrupts, the swaps). A profile of its thread in Kameo (Windows Performance Recorder) showed a third of its
time going to work nobody used: loading each shader for the Xenos renderer that does not draw, refreshing at every swap
the image of a presenter that is not shown, and spinning about 0.1 ms each time it waited for NativeXRenderer. The SDK's
change 76 (`sync_only_lean`, on by default) skips the first two while NativeXRenderer draws, and NativeXRenderer's D135
sleeps at once when it is far behind. Kameo at the same spot: that thread 7.0 % -> 4.4 % of a core, the image the same.
A rewrite of the command processor (a "ring skimmer") was measured first and judged not worth it: this thread is under a
tenth of a core even in Kameo. Turned off with `sync_only_lean = false`.

## NativeXRenderer: the command processor's wait at its signals (2026-11-14)

In this game's songs the command processor thread took about a fifth of a core. Most of the time it waits for the
vertical blank (the game's Synchronize: cheap), but in most sessions it also runs right behind NativeXRenderer's thread
and, before each of its signals to the game, waits for the drawing of what came before it: about 9,000 times a second,
each spent spinning for some 20 µs. NativeXRenderer's D145 makes that wait sleep at once (its thread wakes the command
processor when it gets there): that thread 18.7 % -> 7.2 % of a core at 160 FPS, the frames as even, and no worse with
the game held to four efficiency cores. If stutters appear later on a laptop or a CPU with few threads, this is a change
to look at first (NativeXRenderer's decisions.md, D145). The same update takes from upstream ReXGlue two SDK fixes:
the SPIR-V translator reads a texture's exponent bias from the right word (change 104; no visible change here), and the
command processor sleeps when it has no commands (change 105; no change here, where it rarely runs out).

## Also: registers as local variables in the generated code (2026-10-24)

Not a bug, an optimization of the recompiled code, as in KameoRecomp, GRAWRecomp and POTCAWERecomp: with the SDK's
codegen options `non_volatile_as_local`, `cr_as_local`, `ctr_as_local`, `xer_as_local` and `reserved_as_local`
([`ghmetallica_functions.toml`](../ghmetallica_functions.toml)), the PowerPC registers that no call passes on are
local variables of each function instead of fields of a structure in memory, so the compiler keeps them in host
registers. The C runtime's `setjmp`/`longjmp` (used by the JPEG and PNG decoders linked into the game) are named for
the SDK, and the functions that call `setjmp` keep their registers in the structure.

Unlike those games, the vector registers stay in the structure (`non_volatile_vectors_as_local = false`, an SDK
option added for this game): the compiler that built Guitar Hero: Metallica passes values from a function to the
functions it calls in vector registers that the calling convention says are not used for that (a constant in `v92`
read three calls further down), and as local variables those values would be lost.

Title screen: 0.44 → 0.40 cores (mostly idle, as the menus are since the waits above). A song in Quickplay: 0.84-0.89
cores at 60 FPS.

## Turning it off

Set `ghmetallica_wait_sleep_us = 0` in `ghmetallica.toml`, or start the game with `--ghmetallica_wait_sleep_us=0`:
the threads wait as on the console again. `ghmetallica_wait_smart = false` keeps the slices but not the smarter waits
above.

## The inline Interlocked operations (2026-11-27)

The XDK's inline Interlocked operations (62 sites in 41 functions) disable one core's interrupts around their reserved
load and store. The code generator turned each into the SDK's process-wide lock by default, which GH Warriors of Rock
measured at 10.7 % of a core at 60 FPS and 21.7 % at 120 on four cores. `skip_msr = true`
(`ghmetallica_functions.toml`) leaves each one the host's atomic operation alone, the console's meaning: the pair never
excluded other cores. recomp-tools' `tools/codegen/msr_sites.py` checks every site after each codegen (clean here; it
took `mftb`'s time base field for a register read, fixed there). Not measured in this game yet.
