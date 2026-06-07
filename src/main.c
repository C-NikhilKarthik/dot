/*
 * dot - a small dotfiles manager
 *
 * main.c: program entry point.
 *
 * Phase 1 responsibility:
 *   - read the command the user typed (argv[1])
 *   - decide which sub-command it maps to
 *   - run that sub-command (for now, just placeholder messages)
 *   - print help / an error when the input doesn't make sense
 *
 * Real backup/restore/list logic arrives in later phases. The stub
 * functions below exist so the whole dispatch path can be built and
 * tested today, before any filesystem code exists.
 */

#include <stdio.h>   /* printf, fprintf, stderr            */
#include <string.h>  /* strcmp                             */
#include <stdlib.h>  /* EXIT_SUCCESS, EXIT_FAILURE         */

/*
 * The program's own name. Used in messages so that if the binary is
 * ever renamed we only change it in one place. `static` means this
 * symbol is private to main.c (not visible to other .c files).
 */
static const char *PROG = "dot";

/*
 * Print usage information. `void` in the parameter list explicitly
 * says "this function takes no arguments" (in C, empty () means
 * "unspecified", which is not the same thing).
 */
static void print_help(void)
{
    printf("%s - manage your dotfiles\n\n", PROG);
    printf("Usage: %s <command> [arguments]\n\n", PROG);
    printf("Commands:\n");
    printf("  backup        Copy tracked dotfiles into the backup folder\n");
    printf("  restore       Symlink dotfiles from the backup back into place\n");
    printf("  list          Show the dotfiles currently tracked\n");
    printf("  add <path>    Start tracking a new dotfile\n");
    printf("  help          Show this message\n");
}

/*
 * One stub per command. Each returns an int that becomes the program's
 * exit status: 0 means success, non-zero means failure. Returning the
 * value up through main() lets the shell (and scripts) know whether the
 * command worked -- e.g. `dot backup && echo done`.
 */
static int cmd_backup(void)
{
    printf("backing up...\n");
    return EXIT_SUCCESS;
}

static int cmd_restore(void)
{
    printf("restoring...\n");
    return EXIT_SUCCESS;
}

static int cmd_list(void)
{
    printf("listing...\n");
    return EXIT_SUCCESS;
}

/*
 * `add` will eventually need the path the user wants to track, so it
 * takes argc/argv to read argv[2]. Here we only validate that an
 * argument was given and echo it back.
 */
static int cmd_add(int argc, char *argv[])
{
    if (argc < 3) {
        fprintf(stderr, "%s add: missing path argument\n", PROG);
        fprintf(stderr, "Usage: %s add <path>\n", PROG);
        return EXIT_FAILURE;
    }
    printf("adding %s...\n", argv[2]);
    return EXIT_SUCCESS;
}

/*
 * Entry point.
 *   argc = argument count, including the program name itself.
 *   argv = array of argument strings. argv[0] is the program name,
 *          argv[1] is the first real argument, and so on.
 *
 * Example: `./dot add ~/.zshrc`
 *   argc == 3
 *   argv[0] == "./dot", argv[1] == "add", argv[2] == "~/.zshrc"
 */
int main(int argc, char *argv[])
{
    /* No command given: show help and signal misuse via exit status. */
    if (argc < 2) {
        print_help();
        return EXIT_FAILURE;
    }

    const char *command = argv[1];

    /*
     * strcmp returns 0 when the two strings are equal. (It returns
     * </> 0 for ordering otherwise -- which is why we compare against
     * 0 explicitly rather than treating the result as a boolean.)
     */
    if (strcmp(command, "backup") == 0) {
        return cmd_backup();
    } else if (strcmp(command, "restore") == 0) {
        return cmd_restore();
    } else if (strcmp(command, "list") == 0) {
        return cmd_list();
    } else if (strcmp(command, "add") == 0) {
        return cmd_add(argc, argv);
    } else if (strcmp(command, "help") == 0 ||
               strcmp(command, "--help") == 0 ||
               strcmp(command, "-h") == 0) {
        print_help();
        return EXIT_SUCCESS;
    }

    /* Anything else is an unknown command: report it and show help. */
    fprintf(stderr, "%s: unknown command '%s'\n\n", PROG, command);
    print_help();
    return EXIT_FAILURE;
}
