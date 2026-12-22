# About
This is a small project to help understand the simple board game code breaker. In particular, how best to make guesses as the code breaker. In addition to developing skills with c++ and CMake.

# Rules of the game
This game is usually played with one code maker and one code breaker. The code maker picks 5 pins in order (each pin is associated with one of seven numbers in this implementation) to be the hidden code. The code breaker then guesses a code of 5 pins.

After this guess the code maker tells the code breaker how many pins of their guess are:
 - The correct pin number in the correct place (they call this the number of black pins)
 - The correct pin number in the incorrect place (they call this the number of white pins)

 The code breaker then continues to make guesses and is told how many black or white pins their guess has until they find the maker's code.

# Installation
This project must be built from source using CMake. With CMake installed, and a c++ compiler (capable of compiling c++ 23 code) clone the project then in the project directory run: 
Note the build will install google tests. 
```bash
cmake -B build -S . 
cmake --build build --config Release
```
Now ```build/codebreaker``` should be the file to execute.

# Usage
The program may be run with comand line arguments:
- ```--human-breaker```, the code will be guessed by a human.
- ```--human-maker```, the code will be set by a human.
- ```--computer-breaker```, the code will be guessed by the program.
- ```--computer-maker```, the code will be set by the program.
- ```--pins-only```, this option is only valid with a human maker and allows the human to only put in the black and white pins in response to the computer's guesses.
- ```--guess-details```, shows additional information about each guess (only really makes sense if you are willing to read the code).

By default the program has a human maker, a human breaker, no extra details and pins only is off.
