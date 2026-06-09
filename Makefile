output: main.o breadboard.o components.o slotinfo.o
	g++ main.o breadboard.o components.o slotinfo.o -o MAIN
	rm -r main.o components.o breadboard.o slotinfo.o

main.o: main.cpp
	g++ -c main.cpp

breadboard.o: breadboard/breadboard.cpp breadboard/breadboard.h
	g++ -c breadboard/breadboard.cpp

components.o: components/components.cpp components/components.h
	g++ -c components/components.cpp

slotinfo.o: slotinfo/slotinfo.h slotinfo/slotinfo.cpp
	g++ -c slotinfo/slotinfo.cpp

clean:
	rm -r MAIN