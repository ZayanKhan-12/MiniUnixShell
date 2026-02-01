int main(void){
    //Starts as NULL so getLine() can allocate memory automatically
    char *line = NULL;
    //Size of the allocated buffer
    size_t len = 0;
    //Holds the parsed representation of the command line
    pipeline_t pipeline;
    //Configures how shell responds to signals (Ctrl-C) or (Ctrl-Z)
    setup_signal_handlers();
    //A while loop that as a infinite read-execute loop Read -> Evaluate -> Print -> Loop
    while(1){
        //Displays a msg
        print_prompt();
        //Reads a full line, dynamically resizes the array and breaks if user pressed CTRL+D
        if(getline(&line, &len, stdin) == -1){
            //EOF shell exits cleanly
            break;
        }
        //Removes newline
        strip_newline(line);
        //If user enters input with only spaces/tab it stil continues
        if(line_is_empty(line)){
            continue;
        }
        //Tokenize the inputs, detects pipes "|", redirections "<, >, >>", fill pipeline.commands[], & set pipeline.count
        //If it fails prints syntax error skips execution and shell keeps running
        if(parse_line(line, &pipeline) == ERROR){
            print_error("Syntax error");
            continue;
        }
        //fork() is called, pipe() connects commands, dup2() redirects stdin/stdout, & execvp() runs commands
        execute_pipeline(&pipeline);
        //Commands arrays, duplicates strings, and prevents memory leaks during long shell sessions
        free_pipeline(&pipeline);

        }
        //Frees the input buffer allocted by getline
        free(line);
        //Returns success exit code
        return 0;
}