all: client server
client: Client.o
	g++ -Wall -o Client Client.o
	mv Client ./client1/
	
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
	rm -f ./client1/*.out
	rm -f Server
	rm -f ./server0/*.out
	rm -f ./server0/Server
