crashTech: main.c AGE_DATA.h AGE_DATA.c csv_reader.c csv_reader.h
	gcc -Wall -Wextra -o crashTech main.c AGE_DATA.c csv_reader.c -lm
clean:
	rm -f crashTech
	
.PHONY: clean	

