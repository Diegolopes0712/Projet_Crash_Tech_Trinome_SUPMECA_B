SRC = src/main.c src/csv_reader.c src/year_data.c src/age_data.c src/crash_data.c src/dead_seat.c
HDR = include/csv_reader.h include/year_data.h include/age_data.h include/crash_data.h include/dead_seat.h

crashTech: $(SRC) $(HDR)
	gcc -Wall -Wextra -Iinclude -o crashTech $(SRC) -lm

clean:
	rm -f crashTech

.PHONY: clean
