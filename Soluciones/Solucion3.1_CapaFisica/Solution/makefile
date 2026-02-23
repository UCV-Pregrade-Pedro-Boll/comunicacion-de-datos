all: client server
client: Client.o
	g++ -Wall -o Client Client.o
	cp Client ./client1/
	cp Client ./client2/
	mv Client ./client3/
	
server: Server.o
	g++ -Wall -o Server Server.o 
	mv Server ./server0/
Client.o: Client.cpp Workstation.h Channel.h utilities.h Stack.h Message.h
	g++ -Wall -c Client.cpp
Server.o: Server.cpp Workstation.h Channel.h utilities.h Stack.h Message.h
	g++ -Wall -c Server.cpp

clean:
	rm -f *~
	rm -f core
	rm -f *.o
	rm -f Client
	rm -f ./client1/Client
	rm -f ./client2/Client
	rm -f ./client3/Client
	rm -f ./client1/*.out
	rm -f ./client2/*.out
	rm -f ./client3/*.out
	rm -f Server
	rm -f ./server0/*.out
	rm -f ./server0/server