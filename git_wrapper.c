#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    // 构建传递给 execvp 的参数数组
    char *git_args[argc + 1];
    git_args[0] = "git";
    int contains_rev_parse = 0;
    for (int i = 1; i < argc; i++) {
        git_args[i] = argv[i];
        if (strcmp(argv[i], "rev-parse") == 0) {
            contains_rev_parse = 1;
        }
    }
    git_args[argc] = NULL;

    if (contains_rev_parse) {
        int pipefd[2];
        if (pipe(pipefd) == -1) {
            perror("pipe");
            return 1;
        }

        pid_t pid = fork();
        if (pid == -1) {
            perror("fork");
            return 1;
        }

        if (pid == 0) {
            // Child process: execute git args
            close(pipefd[0]); // Close read end
            dup2(pipefd[1], STDOUT_FILENO); // Redirect stdout to pipe
            close(pipefd[1]);

            execvp("git", git_args);
            perror("execvp");
            return 1;
        } else {
            // Parent process: execute cygpath
            close(pipefd[1]); // Close write end

            pid_t pid2 = fork();
            if (pid2 == -1) {
                perror("fork");
                return 1;
            }

            if (pid2 == 0) {
                // Second child process: execute cygpath
                dup2(pipefd[0], STDIN_FILENO); // Redirect stdin from pipe
                close(pipefd[0]);

                char *cygpath_args[] = {"cygpath", "-wf", "-", NULL};
                execvp("cygpath", cygpath_args);
                perror("execvp");
                return 1;
            } else {
                // Parent process: wait for both children to finish
                close(pipefd[0]);
                int status;
                waitpid(pid, &status, 0);
                waitpid(pid2, &status, 0);
            }
        }
    } else {
        // No rev-parse in arguments, just execute git args
        execvp("git", git_args);
        perror("execvp");
        return 1;
    }

    return 0;
}
