
PILOT_NAME = blablacaen

CC = gcc
CFLAGS = -Wall -Wextra -ansi -pedantic -Wpedantic -g
LDLIBS = -lm

SANITIZE=off
ifeq ($(SANITIZE),on)
CFLAGS += -fsanitize=address
endif

.PHONY: all clean distclean install try

DRIVERS_PATH = ../drivers

all: $(PILOT_NAME)

install: $(DRIVERS_PATH)/$(PILOT_NAME)

try: install
	cd .. ; ./GrandPrix

$(DRIVERS_PATH)/$(PILOT_NAME): $(PILOT_NAME)
	cp $(PILOT_NAME) $(DRIVERS_PATH)

$(PILOT_NAME): $(PILOT_NAME).o follow_line.o node.o acceleration.o astar.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)
	
	
$(PILOT_NAME).o: $(PILOT_NAME).c follow_line.h node.h acceleration.h astar.h
	$(CC) $(CFLAGS) -c $<

follow_line.o: follow_line.c follow_line.h
	$(CC) $(CFLAGS) -c $<	
	
node.o: node.c node.h
	$(CC) $(CFLAGS) -c $<	

astar.o: astar.c astar.h node.h
	$(CC) $(CFLAGS) -c $< $(LDLIBS)	
	
acceleration.o: acceleration.c acceleration.h node.h astar.h follow_line.h
	$(CC) $(CFLAGS) -c $< $(LDLIBS)	
	
distclean: clean
	rm -f $(PILOT_NAME)

clean:
	rm -f *~ *.o
