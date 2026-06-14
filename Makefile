huffman : src/huffman.cpp src/main.cpp
	g++ -I include $^ -o $@

.PHONY : clear
clear : 
	rm -f huffman