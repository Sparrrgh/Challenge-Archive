# Do not crash
This is a challenge series created for a [workshop](https://github.com/CyberSaiyanIT/rhc2026-resources/tree/main/do-not-crash) presented at Romhack Camp 2026.

Its original idea started as a drinking game where everytime the process crashes you take a shot.

The idea behind each challenge is that you must create a file without crashing the process.
To check this the process you pwn is judged by a privileged one that checks if it exited correctly and if the proof file contains the expected nonce.

The expected nonce is sent through a file descriptor to the process and is random for each run, this way you can't reuse it between different runs.

The infrastructure was hosted using [Pwncollege Dojo](https://github.com/pwncollege/dojo/) and ASLR was deactivated using https://github.com/pwncollege/pwnshop/blob/main/pwnshop/templates/disable_aslr.c.

They are themed after the anime Neo Genesis Evangelion, since it was the theme for the camp and I like the anime. Unfortunately I lost the scoreboard, otherwise I would put it here :(