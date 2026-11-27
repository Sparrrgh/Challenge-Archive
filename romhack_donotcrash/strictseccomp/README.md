# Strict Seccomp
| Release Date     | Category      |
| ------------- | ------------- |
| 03/10/2026 | Pwn |

## Original description
Be mindful of what syscall you use...

## Description
Fifth challenge. This is to teach players about the existance of seccomp and force them to not rely on payloads popping shells anymore. This challenge opens on file descriptor 4 the file to be written and the the player has to use the *read* syscall to write there the nonce.