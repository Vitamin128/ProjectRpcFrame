all:async promise
async:async.cc
	g++ -o async async.cc -pthread
promise:promise.cc
	g++ -o promise promise.cc -pthread
.PHONY:
clean:
	rm async promise
