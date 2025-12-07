all:client1 client2 server
client1:client1.cc
	g++ -o client1 client1.cc -std=c++11 -lmuduo_net -lmuduo_base -ljsoncpp -lpthread
client2:client2.cc
	g++ -o client2 client2.cc -std=c++11 -lmuduo_net -lmuduo_base -ljsoncpp -lpthread
server:server.cc
	g++ -o server server.cc -std=c++11 -lmuduo_net -lmuduo_base -ljsoncpp -lpthread

.PHONY: clean
clean:
	rm server client1 client2