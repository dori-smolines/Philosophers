*This project has been created as part of the 42 curriculum by smolines.*

# philosophers

## Description

`philosophers` is a 42 School project centered on the classic **dining philosophers problem**, a well-known illustration of concurrency, resource sharing, and deadlock/starvation prevention.

A number of philosophers sit around a round table with a fork between each pair of them. Each philosopher endlessly cycles through three states — eating, sleeping, and thinking — but needs to pick up both the fork to their left and the fork to their right to eat. The challenge is to simulate this behavior so that:
- No philosopher starves (dies without eating in time).
- Forks are never used by two philosophers at once.
- There are no data races.

This implementation represents each philosopher as a **POSIX thread** (`pthread_create`), with each fork protected by a **mutex** (`pthread_mutex_t`) to guarantee exclusive access. A dedicated monitoring logic checks, for every philosopher, whether too much time has passed since their last meal, and stops the simulation as soon as one philosopher dies (or once everyone has eaten enough times, if that optional limit was given).

To avoid the deadlock that occurs when every philosopher picks up their left fork at the same time, philosophers pick up forks in a different order depending on whether their index is odd or even (`routine_paire` / `routine_impaire`), so at least one philosopher always frees a fork instead of waiting forever.

## Instructions

### Compilation

```bash
make
```

This compiles the source files according to the Norm and produces the `philo` executable. The Makefile includes the required `$(NAME)`, `all`, `clean`, `fclean`, and `re` rules, without unnecessary relinking.

### Usage

```bash
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

- `number_of_philosophers` — number of philosophers (and forks) at the table
- `time_to_die` — time in milliseconds before a philosopher dies if they haven't started eating
- `time_to_eat` — time in milliseconds it takes a philosopher to eat
- `time_to_sleep` — time in milliseconds a philosopher spends sleeping
- `number_of_times_each_philosopher_must_eat` *(optional)* — if given, the simulation stops once every philosopher has eaten this many times

### Example

```bash
./philo 5 800 200 200
```

Simulates 5 philosophers, each dying after 800 ms without eating, taking 200 ms to eat and 200 ms to sleep. The simulation runs until a philosopher dies (since no meal limit was given).

```bash
./philo 5 800 200 200 7
```

Same setup, but the simulation stops once all 5 philosophers have eaten at least 7 times.

### Output format

Every state change is logged with a timestamp in milliseconds and the philosopher's number:

```
timestamp_in_ms X has taken a fork
timestamp_in_ms X is eating
timestamp_in_ms X is sleeping
timestamp_in_ms X is thinking
timestamp_in_ms X died
```

### How it works

1. `main` parses and validates the arguments, then initializes the forks (one mutex per fork) and the philosopher structures.
2. A thread is created for each philosopher (`create_philo`), running a routine that alternates between taking forks, eating, sleeping, and thinking.
3. Each philosopher takes forks in an order depending on parity (even/odd index) to prevent the classic deadlock scenario where everyone grabs their left fork simultaneously.
4. A monitoring routine continuously checks whether any philosopher has exceeded `time_to_die` since their last meal; if so, it flags the simulation as finished and the death is logged.
5. Once a philosopher dies, or once the optional meal count is reached for everyone, all threads are joined and every resource (mutexes, memory) is properly freed.

## Resources

- `man` pages: `pthread_create(3)`, `pthread_mutex_lock(3)`, `pthread_join(3)`, `gettimeofday(2)`, `usleep(3)`
- General documentation on the dining philosophers problem (concurrency, deadlock, and starvation prevention)
- Class references and peer discussions on thread synchronization in C

**AI usage:** AI assistance was used to help draft and structure this README file (organizing sections, describing the simulation's behavior and usage) based on the actual project source code and the official subject requirements. No AI-generated code was used in the implementation of `philosophers` itself; all thread management, synchronization, and simulation logic were written and understood by the author.

## Project Structure

```
.
├── Makefile
├── include/
│   └── philo.h
└── src/
    ├── philo.c        # main entry point, argument validation
    ├── parsing.c       # argument parsing
    ├── atol.c          # string-to-long conversion (libft-style)
    ├── init.c          # forks and philosopher structures initialization
    ├── threads.c        # thread creation and routine dispatch
    ├── routine.c        # eating/sleeping/thinking routines (odd/even fork order)
    ├── monitor.c        # death and meal-count monitoring logic
    ├── util.c           # timing helpers, mutex-protected printing
    ├── error.c          # error handling
    └── free.c           # memory and mutex cleanup
```
