# Philosophers

The dining philosophers problem in C, solved with threads and mutexes. A Hive Helsinki (42 network) project.

![Demo: five philosophers eat three meals each, then with less time one of four dies at 312 ms](docs/demo.gif)

A number of philosophers sit at a round table with one fork between each pair. To eat, a philosopher needs both forks next to them. They eat, sleep and think in a loop, and if one goes too long without eating, they die and the simulation stops. The job is to keep everyone alive without deadlocks or data races.

## Build and run

```bash
make
./philo <philosophers> <time_to_die> <time_to_eat> <time_to_sleep> [meals_each]
```

Times are in milliseconds. Some runs to try:

```bash
./philo 5 800 200 200      # nobody should die; runs until you stop it
./philo 5 800 200 200 7    # stops once everyone has eaten 7 times
./philo 4 310 200 100      # someone dies: there isn't time to eat in turn
./philo 1 800 200 200      # one fork only, so the philosopher dies at 800 ms
```

Each line of output is a timestamp, the philosopher's number and what they did:

```
0 1 has taken a fork
0 1 is eating
200 1 is sleeping
```

## How it works

- **One thread per philosopher**, and one mutex per fork.
- **No deadlock.** Odd and even philosophers pick up their forks in opposite order, so they can't all hold one fork and wait for the next.
- **A monitor** in the main thread checks each philosopher's last meal time about once a millisecond, and ends the run the moment one has starved or everyone has eaten enough.
- **Shared state is protected.** Each philosopher's last meal time has its own mutex, printing goes through one mutex so lines never mix, and the stop flag is atomic.
- **Precise sleeps.** Instead of one long `usleep`, the threads sleep in short slices and check the clock, so a death is reported within a few milliseconds.

## What I learned

How threads share memory, what a data race actually looks like, and why the order you take locks in matters. Timing turned out to be the hard part: getting a death reported on time meant rethinking how the threads sleep.
