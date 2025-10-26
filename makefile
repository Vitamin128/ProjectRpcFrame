demo:demo.cc
	g++ -o demo demo.cc -ljsoncpp
.PHONY:
clean:
	rm demo