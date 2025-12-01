CFLAG= -std=c++11 -I ../build/release-install-cpp11/include 
LDFLAGS = -L ../build/release-install-cpp11/lib -lmuduo_net -lmuduo_base -lpthread

all:server client
server:server.cc
	g++ $(CFLAG) $^ -o $@ $(LDFLAGS)
client:client.cc
	g++ $(CFLAG) $^ -o $@ $(LDFLAGS)
.PHONY:clean
clean:
	rm server client