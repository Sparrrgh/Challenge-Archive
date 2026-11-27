# Must go on
| Release Date     | Category      |
| ------------- | ------------- |
| 03/10/2026 | Pwn |

## Original description
Keep going!

## Description
Fourth challenge. This challenge forces you to learn how data of structs is saved on the stack and is the only challenge with canaries enabled, forcing you to rely on precise offsets.

The objective is to overwrite the struct to contain a valid string, followed by "Ramiel" in hexadecimal, followed by a pointer to your first ROP gadget (ideally a stack pivoting gadget).

If the struct is correctly overwritten it will pass the check and then jump to the overwritten pointer to your first gadget. There are several ways 