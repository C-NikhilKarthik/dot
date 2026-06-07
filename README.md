# dot

A small command-line dotfiles manager, written from scratch in C.

`dot` tracks a list of config files (see [`dotfiles.list`](dotfiles.list)),
copies them into a backup folder, and can symlink them back into place — so
your configs live in one version-controlled directory and can be replicated
onto a new machine.

> **Status: early development.** Argument parsing and the command dispatcher
> work today. `backup`, `restore`, `list`, and `add` are currently
> placeholders that print what they *will* do — the real filesystem logic is
> being built phase by phase (see [Roadmap](#roadmap)).

## Build

Requires `gcc` (or `clang`) and `make`.

```sh
make            # compile to build/dot
make run        # build, then run ./build/dot
make clean      # remove build artifacts
```

## Usage

```sh
./build/dot <command> [arguments]
```

| Command        | What it does                                         |
| -------------- | ---------------------------------------------------- |
| `backup`       | Copy tracked dotfiles into the backup folder         |
| `restore`      | Symlink dotfiles from the backup back into place     |
| `list`         | Show the dotfiles currently tracked                  |
| `add <path>`   | Start tracking a new dotfile                         |
| `help`         | Show usage (also `--help`, `-h`)                     |

Commands return a non-zero exit status on misuse, so they compose in scripts
(`dot backup && dot restore`).

## Configuration

Tracked files are listed one per line in [`dotfiles.list`](dotfiles.list).
`~` is expanded to your home directory; lines starting with `#` are comments.

## Project layout

```
dot/
├── Makefile          # build rules (compile each src/*.c, link to build/dot)
├── dotfiles.list     # the configs to track
├── include/          # shared headers (added as the project grows)
├── src/
│   ├── main.c        # entry point: argument parsing + command dispatch
│   ├── backup.c      # backup logic        (in progress)
│   ├── restore.c     # restore logic       (in progress)
│   └── utils.c       # file/path helpers   (in progress)
└── build/            # compiled output (git-ignored)
```

## Roadmap

- [x] Phase 1 — argument parsing, help, command dispatch
- [ ] Phase 2 — `list`: read and print `dotfiles.list`
- [ ] Phase 3 — utilities: path expansion, file/dir checks, file copy
- [ ] Phase 4 — recursive directory copy
- [ ] Phase 5 — `backup`
- [ ] Phase 6 — `restore` (symlinks)
- [ ] Phase 7 — polish: error handling, edge cases

## License

Personal project — not yet licensed.
