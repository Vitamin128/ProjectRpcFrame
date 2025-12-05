all:client server registry
client:client.cc
	g++ -o client client.cc -std=c++11 -lmuduo_net -lmuduo_base -ljsoncpp -lpthread
server:server.cc
	g++ -o server server.cc -std=c++11 -lmuduo_net -lmuduo_base -ljsoncpp -lpthread
registry:registry.cc
	g++ -o registry registry.cc -std=c++11 -lmuduo_net -lmuduo_base -ljsoncpp -lpthread
	

.PHONY: clean
clean:
	rm server client registry