crashTech: main.c AGE_DATA.c AGE_DATA.h year_data.c year_data.h crash_data.c crash_data.h csv_reader.c csv_reader.h
	gcc -Wall -Wextra -o crashTech main.c AGE_DATA.c year_data.c crash_data.c csv_reader.c -lm

clean:
	rm -f crashTech

.PHONY: clean

