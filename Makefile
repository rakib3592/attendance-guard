CFLAGS = -std=c99 -Wall -Wextra -O2

attendance: attendance.c
	$(CC) $(CFLAGS) -o $@ attendance.c

test: attendance
	sh test.sh

clean:
	rm -f attendance
