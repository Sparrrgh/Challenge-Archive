# Tiny seccomp
| Release Date     | Category      |
| ------------- | ------------- |
| 03/10/2026 | Pwn |

## Original description
Use tiny syscalls ;)

## Description
Sixth challenge. This is to teach players that x86 syscalls can be used in x64 processes and it bypasses the seccomp if it only blocks x64 syscalls.

I honestly wanted to do a more elegant challenge, by loading a shared object containing gadgets useful for x86 syscalls. Since it was a last-minute addition to the roster, I simply wrote with assembly the gadget directly in the challenge.