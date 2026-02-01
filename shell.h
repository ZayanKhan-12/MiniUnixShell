#define MAX_ARGS 64

typedef struct command{
    //NULL- terminated argument list
    char *argv[MAX_ARGS];
    //Represents input redirection using <
    char *input_file;
    //Represents output redirection using > or >>
    char *output_file;
    //Distinguishes between > overwrite or appned >>
    int append;
} command_t;

typedef struct pipeline{
    //A dynamic array of command_t
    command_t *commands;
    //# of commands in the pipline
    int count;
} pipeline_t;