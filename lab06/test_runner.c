#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

#define MAX_LINE 256
#define MAX_ARGS 100

int tests_total = 0;
int tests_passed = 0;
int tests_failed = 0;

void display_test_results(void);
void display_summary(void);
int run_test(char *args[]);

int main()
{
    //Opens tests.txt
    FILE *tests_file;
    char line[MAX_LINE];

    tests_file = fopen("tests.txt", "r");

    //Error for missing file
    if(tests_file == NULL)
    {
        perror("Unable to open tests.txt");
        return 1;
    }

    //Reads file one line at a time using fgets()
    while(fgets(line, sizeof(line), tests_file) != NULL)
    {
        //Removes newline character
        char *newline = strchr(line, '\n');

        if(newline != NULL)
        {
            *newline = '\0';
        }

        //Skips blank lines and comments
        char *command = line;

        while(*command == ' ' || *command == '\t')
        {
            command++;
        }

        if(*command == '\0' || *command == '#')
        {
            continue;
        }

        char display[MAX_LINE];
        strcpy(display, command);

        //Parse each test command into an array
        char *args[MAX_ARGS];
        int count = 0;

        //Tokenize the line into individual arguments
        char *token = strtok(command, " \t");

        while(token != NULL && count < MAX_ARGS - 1)
        {
            args[count] = token;
            count++;

            token = strtok(NULL, " \t");
        }

        args[count] = NULL;

        //Skips if no command was found
        if(count == 0)
        {
            continue;
        }

        tests_total++;

        printf("\n----------------\n");
        printf("Running test: %s\n", display);

        //Prints test starting message
        display_test_results();

        //Run the testss
        if(run_test(args) == 0)
        {
            printf("Result: PASS");
            tests_passed++;
        }
        else
        {
            printf("Result: FAIL");
            tests_failed++;
        }
    }

    //Closes input file after processing all tests
    if(fclose(tests_file) != 0)
    {
        perror("Error closing test plan!");
        return 1;
    }

    display_summary();

    return tests_failed > 0 ? 1 : 0;
}


//Prints a message when a test starts
void display_test_results(void)
{
    printf("Test starting...\n");
    printf("----------------\n");
}


//Executes test command using fork() and execvp()
int run_test(char *args[])
{
    //fork() to create a child process
    pid_t pid = fork();

    if(pid < 0)
    {
        perror("fork");
        return 1;
    }

    //Child process
    if(pid == 0)
    {
        execvp(args[0], args);

        perror(args[0]);

        _exit(127);
    }

    //Parent process waits for chiild
    int status;
    pid_t result;

    do
    {
        result = wait(&status);
    }
    while(result == -1 && errno == EINTR);

    if(result == -1)
    {
        perror("wait");
        return 1;
    }

    //Checks childs exit status
    if(WIFEXITED(status) && WEXITSTATUS(status) == 0)
    {
        return 0;
    }
    else
    {
        return 1;
    }
}


//Prints the final test summary
void display_summary(void)
{
    printf("\n------------------\n");
    printf("TEST SUMMARY\n");
    printf("------------------\n");

    printf("Tests executed: %d\n", tests_total);
    printf("Tests passed:   %d\n", tests_passed);
    printf("Tests failed:   %d\n", tests_failed);

    printf("------------------\n");
}
