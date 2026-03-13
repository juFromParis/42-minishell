*This project has been created as part of the 42 curriculum by jderachi, vtaniga.*

## Description
This project aims at developing a custom version of Bourne Again Shell, an interactive command line interpreter for Unix-like operating systems. Our implementation follows the guidelines of the minishell project of the 42 curriculum.

After a parsing step, command lines are interpreted usign the `execve` system call.

Our project fulfills both mandatory and bonus parts requirements.
use of AI in our project.
AI has been used along the development of the project to assist in norming, testing and debugging implementation details.

## Instructions

### Compilation Rules
```bash
make                # Build the project
make re             # Rebuild from scratch
make fclean         # Clean all generated files
make bonus          # Build with bonus features
```

## Resources
- [POSIX norm](https://en.wikipedia.org/wiki/POSIX)
- [Bash manual](https://www.gnu.org/software/bash/manual/bash.html)
- [The Linux Command Line](https://linuxcommand.org/tlcl.php)
