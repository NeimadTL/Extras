# DEFENDER-001: Operation Login Storm

A beginner defensive security lab written in C.

## Objective

Simulate a login service experiencing repeated failed authentication attempts and implement basic IP-based detection and blocking.

## Scenario

A simulated attacker repeatedly attempts to authenticate using different usernames.

The program tracks failed login attempts by source IP address and blocks an IP after three failures.

## Concepts explored

- C structures (`struct`)
- Arrays and array bounds
- Pointers and function arguments
- String handling
- State tracking
- Basic security event detection
- Authentication abuse mitigation
- Defensive logging

## Current status

- [x] Analyze simulated login events
- [x] Identify suspicious IP addresses
- [x] Implement per-IP failed-attempt tracking
- [x] Finalize blocking and error handling
- [x] Test array capacity and edge cases
- [x] Improve security logging

## Limitations

This is an educational simulation. It does not implement a real authentication service, network firewall, or production-grade intrusion prevention system.

## Build

```bash
gcc -Wall -Wextra -Wpedantic -std=c11 \
    src/login_storm.c -o login_storm
```

## Purpose

To develop practical C programming, Linux, and defensive security skills through progressively more realistic incident simulations.

