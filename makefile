test:test.cc
	g++ -o test test.cc -ljsoncpp
.PHONY:
clean:
	rm test