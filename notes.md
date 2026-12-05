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

## Creating a shell 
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
	- Difference between cerr and perror 
		- Its the same as figuring out the difference between printf vs cout 
	 
	