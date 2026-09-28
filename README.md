# Lab 3 - IPC: Pipes

## Part 1: Two-way pipes (pipes_processes1.c)
P1 sends a string to P2, P2 appends "howard.edu", asks for a second input, appends it, and sends the result back. P1 appends "gobison.org" and prints it.

Compile and run:

    gcc pipes_processes1.c -o pipes_processes1
    ./pipes_processes1

Sample session:

    Input : www.geeks
    Output : www.geekshoward.edu
    Input : helloworld
    Output : www.geekshoward.eduhelloworldgobison.org

## Part 2: Chaining three processes (pipes_processes3.c)
Runs `cat scores | grep <arg> | sort` using two pipes and three processes.

Compile and run:

    gcc pipes_processes3.c -o pipes_processes3
    ./pipes_processes3 28

Output:

    Houston 44 28 .611
    Indiana 45 28 .616
    Oklahoma City 44 28 .611
    Utah 44 28 .611
