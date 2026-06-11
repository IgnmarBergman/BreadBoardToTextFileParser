output: main.o breadboard.o components.o slot.o fileinteract.o
	g++ main.o breadboard.o components.o slot.o fileinteract.o -o MAIN
	rm -r main.o components.o breadboard.o slot.o fileinteract.o

main.o: main.cpp
	g++ -c main.cpp

breadboard.o: breadboard/breadboard.cpp breadboard/breadboard.h
	g++ -c breadboard/breadboard.cpp

components.o: components/components.cpp components/components.h
	g++ -c components/components.cpp

slot.o: slot/slot.h slot/slot.cpp
	g++ -c slot/slot.cpp

fileinteract.o: fileinteract/fileinteract.h fileinteract/fileinteract.cpp
	g++ -c fileinteract/fileinteract.cpp

clean:
	rm -r MAIN breadboard.o components.o fileinteract.o slot.o main.o