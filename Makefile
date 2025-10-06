CC = gcc
CFLAGS = -Wall -Wextra -g
LDFLAGS = -lm
SOURCES = $(wildcard *.c)
OBJECTS = $(SOURCES:.c=)

build: clean_nooutput $(OBJECTS)
	@echo "++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++"
	@echo "Created object files: $(OBJECTS)"
	@echo "----------------------------------------------------------------"

%: %.c
	@$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

clean:
	rm -f $(OBJECTS)

clean_nooutput:
	@rm -f $(OBJECTS) > /dev/null