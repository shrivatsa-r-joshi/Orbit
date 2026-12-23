### Introduction 
1. Shell - command interpreter that sits between the user and the operating system 
2. The terminal and the shell are not the same - temrinal provides the GUI and the **Shell** provides the program running inside that terminal 
3. The things that we have to **implement** :
  - A command-line input loop 
  - A lexer and parser 
  - A command executor 
  - Built-in command handling 
  - Process creating and management 
  - Input/Output redirection 
  - Piper and inter-process communication 
4. POSIX - Portable operating system interface that defines the language interface between application programs and the UNIX operating system. 

### How a shell interacts with the operating system 
Every process has a unique ID (PID) 

**fork()** 
  - creates a new child process by duplicating the calling process
  - *0* - Inside the child process
  - *Positive Integer* - Inside the parent ; value is child's PID
  - *-1* - Process creating failed 

**exec()**
  - Replaces the current process's program with a new program 
  - Contains several variants 


### Understanding the syntax 
- argc = 
- argv = 
- parse = process of taking raw input and understanding its strcuture and meaning according to a set of rules
	- it take the word and then breaks into parts that the computer can understand -  "echo" -> "Hello" -> "world" ->  NULL
- #pragma once - This tells the complier to include the header only once per translation unit. 
- ICANON - Controls the canonical input and waits until the enter is pressed in terminal 
- ECHO - characters are automatically displayed !
- ifndef - stands for "if not defined" -> its a preprocessor directive used to prevent a header file from being included multiple times 

## Creating a shell 
- 0 -> ON SUCCESS
- -1 -> ON ERROR
- PART 1 - 
	- We need to create a endless loop and let the user to enter a string
		string read_line() {
		string buffer;
		int c;
	
		while((c = cin.get()) != EOF && c != '\n' ) {
			buffer += static_cast<char>(c);
	
			if(buffer == "exit") {
				cout <<"Have a nice day!";
				break;
			}
		}
	
	
			return buffer;
	}
	- This is wt i came up with , here we are checking whether we hit EOF or a empty space and then convert then stop 

- 1.B 
	- Parsing - The computer must understand the commands that the user is typing 
	- isspace = Used to delete spaces , tabs and whitespace characters 
	- static_cast = used to explicitly convert a value from one data type to another 
	- When we type "ls" into a terminal , our shell doesnt contain the implementation of ls 
	- Instead it asks the operating system to execute an external program
		- fork() - Creates a child process
		- execvp() - Replaces the child process with the requested program 
		- waitpid() - Makes the parent wait for the child process
		- argv - Array of executable passed to the executable 

- PART 2 -
	- Implementing cd -
		- When we execture fork() the os creates a child process , this inherits the parents current working dir
		- Executing cd in a child process , only the child's dir changes it doesnt change the parent dir
		- For this we use chdir() from unistd.h library 
		- getenv()[https://www.man7.org/linux/man-pages/man3/getenv.3.html] function searched the environment list to find the env var name 
	- Q. Difference between cerr and perror 
		- Its the same as figuring out the difference between printf vs cout 
		- printf() : Relies on format specifiers to interpret data types
		- cout : Type-safe. It automatically determines the data type of the variable being output and applies appropriate formatting
		- Generally printf() is considered faster due to its lower level implementation 
		- perror() -> prints an error message based on the "errno" variable
		- cerr() -> C++ output stream that lets you print your own error message
	- If tokens[0] == cd , and then we will have two if statements one is with arguments and the other is without arguments -> tokens.size() == -1 then it should lead to "HOME" -> const char* home = getenv("HOME) ..
	- And the one with arguments will use chdir(tokens[1].c_str() != 0)

- PART 2.A
	- Changing the prompt head -> for this we use cwd(current working directory) , if getcwd(cwd, sizeof(cwd)) == nullptr , then we will return "orbit" then if pos (path.find_last_of("/")) is string::npos then return path
	- For handling the root dir , we check whether pos == length of path -1 && pos == 0 , return "/"
	- So now the shell is working with all the basic features , but still the autocomplete is not working for which we have 
		- My thinking :
			- For example we want to cd into a folder , when the user writes the command and presses "tab" we will check whether the string that we got matches any of the given string and if yes then we will replace the entire string with the matched string .....
		- Research : [https://tiswww.case.edu/php/chet/readline/readline.html#How-Completing-Works]
			- The Readline library provides the user interface to completion and two of the most comman completion functions : fileName and userName  
			- readline reads a line from the terminal and return it , using prompt as a prompt . If prompt is NULL or empty string , readline doesn't issue a prompt. 
			- And this can be customized by putting commands in an initialization file (inputrc file). 
			- There are different types of completions 
				1. Command Completion 
				2. File and directory completion 
				3. Argument Completion 
				4. Fuzzy Completion 
	- We are using *termios* for this part of the project 
	- RAII - Resource acquistion is Initialization -> allows us to associate resource cleanup with an object's lifetime  
	- When we press BACKSPACE , the terminal typically sends one of these character values
		- 127 (DEL) commonly used by terminal emulators
		- 8 (BS) used by some config
		- So we just convert the input from character to int type and then check whether its similar to any of these integers , if yes then we will check whether buffer is empty if no then pop otherwise continue
	- stringstream -> allows strings to be treated as input and output streams. can be used to extract data from strings like cin and build strings by inserting values like cout 
	- getline() -> used to read an entire line of text from an input stream -> getline(stream , str, delim)
		- stream -> input stream from where characters are read
		- str -> string where the input is stored after being read from the stream 
		- delim -> Delimiter is a character where getline stops to read the data
	- So after completing the basic autocompletion , I figured out that autocomplete is not working for "folders" and "files"
	- ![tab_error](image.png) Errors that i encountered , when i press tab the line is printing again and again , rather than just shifiting to the next option and also there is another problem currently that is folders and files are not being autocompleted

	- Customizing the shell : 
		- So i created a glyph logo for orbit using claude and its incoporated in the jetbrains mono nerd font , but the problem is if the user is using someother nerd font , then he will not see this logo 
		- For this acc to chatgpt , we are going to extract the standalone glyph file 
		- Hence this didnt work , so we are back to normal prompt head ![prompt_head_image](image_1.png)

	- Hence I am back after 6 days and I am not able to understand any code , but still I thought i had fixed my autocomplete bug, but no the bug still there and its irritating me !!! I am now thinking of re-writing the entire tab function because thats the last thing that is left. These are the side effects of writing the code *AI* . Actual *"SLOP CODE"*
	- What suddenly it started to work !! I just rewrote the same exact code , OMGG !!!

- PART 2.B :
	- Now we will implement history and arrow keys to work: 
		- 

	


	 

# Technical Difficulties 
- Non-fast-forward rejection -> Push is being rejected because your local main branch is behing the remote Github main branch 
- 