
clean:
	rm -f *.o
all: bme

bme: BME280.cpp
	g++ -o bme -g BME280.cpp -L/home/ghdata/GHLib -lghcom 



