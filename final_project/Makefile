OPT ?= -O3

CFLAGS = -std=gnu11 $(OPT) -Wall -Wextra -Wpedantic -Wstrict-aliasing -static
EXEC = testing

all: $(EXEC)

%: %.c
	$(CC) -o $@ $< $(CFLAGS)
	
clean: 
	@rm -f $(EXEC)
