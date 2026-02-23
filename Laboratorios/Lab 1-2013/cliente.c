#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

struct sockaddr_in servidor;
struct sockaddr my_addr;
struct hostent *host;
int misocket;

char mensaje[]="Muchos años despues, frente al peloton de fusilamiento, el coronel Aureliano Buendia habia de recordar aquella tarde remota en que su padre lo llevo a conocer el hielo. Macondo era entonces una aldea de 20 casas de barro y ca#abrava construidas a la orilla de un rio de aguas diafanas que se precipitaban por un lecho de piedras pulidas, blancas y enormes como huevos prehistoricos. El mundo era tan reciente, que muchas cosas carecian de nombre, y para mencionarlas habia que se#alarlas con el dedo.";


int main(int argc, char **argv)
{
	
	char buffer[256];
	misocket=socket(AF_INET, SOCK_STREAM, 0);
	int ack_esperado=0;
	int ack_recibido;

	host=gethostbyname(argv[1]);
	
	bzero((char *) &servidor, sizeof(servidor));
	servidor.sin_family=AF_INET;
	//servidor.sin_addr = *((struct in_addr *)host->h_addr);
	bcopy((struct sockaddr *)host->h_addr, (struct sockaddr *)&servidor.sin_addr,host->h_length);
	servidor.sin_port=atoi(argv[2]);
		
        connect(misocket, (struct sockaddr *)&servidor, sizeof(servidor));

	size_t longitud_mensaje=strlen(mensaje);
	char mensaje_aux[longitud_mensaje];
	bzero(mensaje,256);
	int tam=strlen(mensaje);
	
	write(misocket,(int *) tam,longitud_mensaje);
	
	while(longitud_mensaje)
	{
		strcpy(mensaje_aux," ");
		bzero(mensaje_aux,strlen(mensaje)-256);
		strcpy(mensaje,mensaje_aux);
		memmove(mensaje,mensaje+255,strlen(mensaje+255));
		write(misocket,mensaje_aux,sizeof(mensaje_aux));
		read(misocket,buffer,255);
		ack_recibido=atoi(buffer);
		if(ack_esperado==ack_recibido){ack_esperado=ack_recibido;} //Si el ACK es el que es continuo enviado
		else{write(misocket,mensaje_aux,sizeof(mensaje_aux));}		//Si el ack no es el que espero reenvio
					
	}
		

        //fgets
        
        return 0;
}
