
all: bme

bme: BME280.cpp
	g++ -o bme -g BME280.cpp -L/home/ghdata/GHLib -lghcom 
clean:
	rm -f *.o
	rm -f bme



