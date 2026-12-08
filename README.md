<div align="center">

# 🐚 minishell

**A small Unix shell written in C, modeled on bash.**

![Language](https://img.shields.io/badge/language-C-blue?style=flat-square&logo=c)
![School](https://img.shields.io/badge/school-1337%20%7C%2042-black?style=flat-square)
![Team](https://img.shields.io/badge/team-2%20people-orange?style=flat-square)
![Platform](https://img.shields.io/badge/platform-Linux%20%7C%20macOS-lightgrey?style=flat-square)

</div>

---

## 📖 About

`minishell` is a command-line interpreter that reads what you type, parses it, and runs it the way bash would. It handles quotes, environment variables, pipes, redirections, heredocs and signals, and it has its own versions of the shell builtins.

```console
minishell$ export NAME=1337
minishell$ echo "Hello $NAME" | cat -e
Hello 1337$
minishell$ cat << EOF > out.txt
> heredoc with $NAME
> EOF
minishell$ notacmd
minishell: notacmd: command not found
minishell$ echo $?
127
```

---

## ✨ Features

| Feature | Details |
|---|---|
| **Prompt and history** | Interactive prompt with command history, built on GNU `readline` |
| **Commands** | Finds and runs programs through `PATH`, or by relative or absolute path |
| **Quotes** | `'single'` quotes prevent all expansion, `"double"` quotes allow `$` expansion |
| **Expansion** | `$VAR` environment variables and `$?`, the exit status of the last command |
| **Pipes** | `cmd1 \| cmd2 \| cmd3`, with as many commands as you want |
| **Redirections** | `<` input · `>` output · `>>` append · `<<` heredoc (with expansion) |
| **Signals** | `Ctrl-C` shows a new prompt · `Ctrl-D` exits · `Ctrl-\` does nothing |
| **Syntax errors** | Detects unclosed quotes and misplaced `\|`, `<` and `>` tokens, like bash |
| **Memory** | A garbage collector frees everything that was allocated |

### 🔧 Builtins

| Command | Behavior |
|---|---|
| `echo` | With the `-n` option |
| `cd` | With a relative or absolute path |
| `pwd` | Prints the current directory |
| `export` | Sets variables, or lists them when called without arguments |
| `unset` | Removes variables |
| `env` | Prints the environment |
| `exit` | With an optional exit status |

---

## 🧩 How it works

```
 input line
     │
     ▼
┌─────────────┐   ┌──────────────┐   ┌─────────────┐   ┌───────────┐   ┌──────────────┐
│  syntax     │──►│ tokenization │──►│  expansion  │──►│  joining  │──►│  execution   │
│  check      │   │  words, |,   │   │ $VAR, $?,   │   │ tokens ──►│   │ builtins,    │
│ quotes, |,  │   │  <, >, <<,   │   │ quote       │   │ commands  │   │ fork/execve, │
│ redirects   │   │  >>          │   │ removal     │   │           │   │ pipes, redir │
└─────────────┘   └──────────────┘   └─────────────┘   └───────────┘   └──────────────┘
      └──────────────── parsing ────────────────────────────┘          └── execution ──┘
```

| Folder | Contents |
|---|---|
| `parssing/src_prs/syntax/` | Syntax error checks and the `SIGINT` handler |
| `parssing/src_prs/tokens/` | Splits the line into tokens |
| `parssing/src_prs/expand/` | Variable expansion, including inside heredocs |
| `parssing/src_prs/joining/` | Groups tokens into commands |
| `parssing/garbage_collectore/` | Tracks allocations so they can all be freed |
| `execution/src/` | Running commands, pipes and redirections |
| `execution/builtins/` | `cd`, `echo`, `env`, `exit`, `export`, `pwd`, `unset` |
| `execution/env/` | The environment as a linked list |
| `utils/` | String and memory helper functions |

---

## ⚙️ Build and run

**Requirement:** the GNU `readline` library.

```bash
# Debian / Ubuntu
sudo apt install libreadline-dev

# macOS
brew install readline
```

```bash
git clone https://github.com/Mohammed7964/minishell.git
cd minishell
make
./minishell
```

| Rule | Action |
|---|---|
| `make` / `make all` | Builds `minishell` |
| `make clean` | Removes object files |
| `make fclean` | Removes object files and the binary |
| `make re` | Rebuilds from scratch |

The code compiles with `cc -Wall -Wextra -Werror`. The Makefile uses Homebrew's `readline` when it is installed, and the system one otherwise.

---

## 👥 Team

| | Login | GitHub | Part |
|---|---|---|---|
| 🧠 | [**mel-badd**](https://profile.intra.42.fr/users/mel-badd) | [@Mohammed7964](https://github.com/Mohammed7964) | Parsing: syntax checks, tokenization, expansion, joining, garbage collector |
| ⚙️ | [**omaezzem**](https://profile.intra.42.fr/users/omaezzem) | [@omaezzem](https://github.com/omaezzem) | Execution: builtins, pipes, redirections, environment, heredoc expansion |

---

<div align="center">

Made at **1337 Khouribga** 🇲🇦

</div>
