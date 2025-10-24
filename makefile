# Compiler
CC = gcc
# Compiler flags: -Wall (all warnings), -Wextra (extra warnings), -std=c99 (use C99 standard)
CFLAGS = -Wall -Wextra -std=c99 -o

# Default rule: build all executables
all: football_scores temp_convert

# Rule to build the football scores executable
football_scores: football.c
	$(CC) $(CFLAGS) football_scores football.c

# Rule to build the temperature conversion executable
# We add -lm to link the math library (though not strictly needed for this code, it's good practice for C programs)
temp_convert: temperature.c
	$(CC) $(CFLAGS) temp_convert temperature.c -lm

# Rule to clean up compiled files
clean:
	rm -f football_scores temp_convert