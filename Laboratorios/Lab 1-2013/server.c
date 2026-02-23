#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

struct sockaddr_in cliente, servidor;
int misocket;
int backlog=5;

int main(int argc, char **argv)
{
	int puerto, aux,i;
	char buffer[2000];
	
	misocket=socket(AF_INET, SOCK_STREAM, 0);
	puerto=atoi(argv[1]);
	bzero((char *) &servidor, sizeof(servidor));
	servidor.sin_family=AF_INET;
	servidor.sin_addr.s_addr=INADDR_ANY;
	servidor.sin_port= htons(puerto);
		
        bind(misocket, (struct sockaddr*)&servidor, sizeof(servidor));

        listen(misocket, backlog);
	
	socklen_t clilen = sizeof(cliente);
        aux=accept(misocket, (struct sockaddr *)&cliente, &clilen);

        read(aux,buffer,255);
    	int num_paquetes=atoi(buffer);
	bzero(buffer,2000);	

	for(i=0;i<num_paquetes;i++)
	{	
		/*strcpy(," ");
		bzero(,);
		strcpy();
		memmove();*/
	}

        printf("El mensaje es: %s\n",buffer);
        close(misocket);
        return 0;
}
