# hungry-bars
Lately I find myself needing to monitor a long program that I have no idea of when it will complete.
I decided to study a little bit how progress bars and ETA estimation work.

## Target use case
My use case evaluates a predicate for all elements in a range and:
  * I know in advance the total number of elements
  * evaluating the predicate on two different inputs is supposed to take the same amount of time

those hypotheses simplify the ETA calculation.

## Mechanism for monitoring progress
Monitoring progress will consume resources that otherwise would be destined to completing the target task.
It's important that the monitoring overhead is as low as possible.

### Multi-threaded
  * a worker thread processes the elements and updates a shared counter.
  * a monitoring thread wakes up every 2 seconds and performs the logging and estimation logic.

A maximum delay of 2 seconds may be added to the total runtime added by the monitoring thread.
A solution could be raising the frequency of monitor checks.

### Single-threaded
The computation logic and monitoring logic are put in the same loop.
To reduce the monitoring overhead, we could trigger an update every `k` iterations.
We can dynamically change `k` to control the frequency of updates.

> con: update frequency is limited by the processing time of a single element

## What I want to extract out of this demo
This is the first time I'm interested in **energy measurements** of applications.
I've always been too much focused on application latency, but recent times force us to prioritize different metrics.

Energy may not be relevant for small-scale domestic simulations, but as some scale it will be.
Measuring energy consumption is the first step.

