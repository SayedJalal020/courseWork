#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <string.h>
#include <errno.h>
#include <sys/wait.h>

#define MAX_LINEL   1024
#define MAX_ARGS      64
#define MAX_ARGLEN    64
#define ERROR_MESSAGE 80

int getcmd();
int parse_cmdbuf(char cline[], char *cargv[]);

char  raw_cmdline[MAX_LINEL];
char  cmdbuf[MAX_LINEL];
char  *cmd[MAX_ARGS];
char  syntax_error[ERROR_MESSAGE];

int main(int argc, char *argv[], char *envp[])
{
    int i, count;
    while (1)
    {
        fflush(stdout);
        printf("\r\ns_sh> ");
        fflush(stdout);
        count = getcmd();
        if (count < 0)
        {
            printf("\r\n  error: %s\r\n", syntax_error);
            continue;
        }
        if (raw_cmdline[0] == '\0')
            continue;
        if ((count < 1) || (cmd[0] == NULL))
            continue;
        if (strcmp(cmd[0], "exit") == 0)
        {
            printf("\r\nExiting program. \r\n");
            fflush(stdout);
            break;
        }
        printf("Parsed command line %s into:\n", raw_cmdline);
        fflush(stdout);
        for (i = 0; i < count; i++)
        {
            printf("cmd[%d] ==> %s\n", i, cmd[i]);
            fflush(stdout);
        }
        if (cmd[0] != NULL)
        {
            pid_t pid = fork();
            if (pid < 0)
            {
                printf("fork() failed: %s\n", strerror(errno));
                fflush(stdout);
                continue;
            }
            if (pid == 0)
            {
                execve(cmd[0], cmd, envp);
                perror("execve");
                _exit(1);
            }
            else
            {
                int status = 0;
                if (waitpid(pid, &status, 0) < 0)
                {
                    printf("waitpid() failed: %s\n", strerror(errno));
                    fflush(stdout);
                }
                else
                {
                    if (WIFEXITED(status))
                        printf("\n\nmy child exited with code: %d\n", WEXITSTATUS(status));
                    else if (WIFSIGNALED(status))
                        printf("\n\nmy child exited due to signal: %d\n", WTERMSIG(status));
                    else
                        printf("\n\nmy child exited (status: 0x%x)\n", status);
                    fflush(stdout);
                }
            }
        }
    }
    return 0;
}

int getcmd(void)
{
    int i, j, bytesread, byteswritten;
    char  bytebuf[16];
    i = 0;
    cmdbuf[i] = '\0';
rd_loop:
    bytesread = read(0, bytebuf, 1);
    while ((bytesread == 1) && (bytebuf[0] != '\r') && (bytebuf[0] != '\n') && (i < (MAX_LINEL - 1)))
    {
        if (bytebuf[0] == 000)
        {
            ;
        }
        else if ((bytebuf[0] == 010) || (bytebuf[0] == 0177))
        {
            if (i > 0)
            {
                i--;
                cmdbuf[i] = '\0';
            }
            bytebuf[0] = 010;
            bytebuf[1] = ' ';
            bytebuf[2] = 010;
            byteswritten = write(1, bytebuf, 3);
            (void)byteswritten;
        }
        else
        {
            cmdbuf[i] = bytebuf[0];
            i++;
            cmdbuf[i] = '\0';
            byteswritten = write(1, bytebuf, 1);
            (void)byteswritten;
        }
        bytesread = read(0, bytebuf, 1);
    }
    if ((bytesread < 0) && (errno == EINTR))
        goto rd_loop;
    if (bytesread == 0)
        exit(0);
    cmdbuf[i] = '\0';
    bytebuf[0] = '\r';
    bytebuf[1] = '\n';
    byteswritten = write(1, bytebuf, 2);
    (void)byteswritten;
    strcpy(raw_cmdline, cmdbuf);
    j = parse_cmdbuf(cmdbuf, cmd);
    return j;
}

int parse_cmdbuf(char cline[], char *cargv[])
{
    int i, j, done, inquote, start_i;
    inquote = 0;
    done = 0;
    i = 0;
    j = 0;
    while ((cline[i] != '\0') && (i < (MAX_LINEL - MAX_ARGLEN)))
    {
        for (; (cline[i] == ' ') || (cline[i] == '\t'); i++);
        cargv[j] = &cline[i];
        start_i = i;
        if (cline[i] == '\0')
            break;
        for (; (((inquote == 1) && (cline[i] == 32)) || (cline[i] > 32)) && (cline[i] < 127) && ((i - start_i) < (MAX_ARGLEN - 1)); i++)
        {
            if ((inquote == 0) && (cline[i] == '"'))
            {
                inquote = 1;
                cargv[j]++;
            }
            else if ((inquote == 1) && (cline[i] == '"'))
            {
                inquote = 0;
                cline[i] = '\0';
            }
        }
        if (cline[i] == '\0')
            done = 1;
        else
            cline[i] = '\0';
        i++;
        if (j < (MAX_ARGS - 1))
            j++;
        else
            done = 1;
        if (done)
            break;
    }
    cargv[j] = (char *)NULL;
    if (inquote == 1)
    {
        sprintf(syntax_error, "parse_cmd: quote never closed");
        return -1;
    }
    return j;
}

