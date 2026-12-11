# Philosophers

A threaded implementation of the Dining Philosophers problem for the 42 curriculum. Each philosopher is represented by a thread and forks are synchronized with mutexes.

## Build

Requirements: `gcc`/`cc`, `make`, and POSIX threads.

```bash
cd philo
make
```

## Usage

```bash
./philo <number_of_philosophers> <time_to_die> <time_to_eat> <time_to_sleep> [number_of_times_each_must_eat]
```

Times are specified in milliseconds.

Example:

```bash
./philo 5 800 200 200
./philo 5 800 200 200 7
```

The optional final argument ends the simulation after every philosopher has eaten that many times.
