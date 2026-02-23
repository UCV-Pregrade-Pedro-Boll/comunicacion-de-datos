

#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <netinet/in.h>
#include <netdb.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <errno.h>


char mensaje[]="Muchos años despues, frente al peloton de fusilamiento, el coronel Aureliano Buendia habia de recordar aquella tarde remota en que su padre lo llevo a conocer el hielo. Macondo era entonces una aldea de 20 casas de barro y canhabrava construidas a la orilla de un rio de aguas diafanas que se precipitaban por un lecho de piedras pulidas, blancas y enormes como huevos prehistoricos. El mundo era tan reciente, que muchas cosas carecian de nombre, y para mencionarlas habia que senhalarlas con el dedo.";

int Lee_Socket (int fd, char *Datos, int Longitud)
{
	int Leido = 0;
	int Aux = 0;


	if ((fd == -1) || (Datos == NULL) || (Longitud < 1))
		return -1;

	while (Leido < Longitud)
	{
		Aux = read (fd, Datos + Leido, Longitud - Leido);
		if (Aux > 0)
		{

			Leido = Leido + Aux;
		}
		else
		{

			if (Aux == 0) 
				return Leido;
			if (Aux == -1)
			{

				switch (errno)
				{
					case EINTR:
					case EAGAIN:
						usleep (100);
						break;
					default:
						return -1;
				}
			}
		}
	}

	return Leido;
}


int Escribe_Socket (int fd, char *Datos, int Longitud)
{
	int Escrito = 0;
	int Aux = 0;


	if ((fd == -1) || (Datos == NULL) || (Longitud < 1))
		return -1;


	while (Escrito < Longitud)
	{
		Aux = write (fd, Datos + Escrito, Longitud - Escrito);
		if (Aux > 0)
		{

			Escrito = Escrito + Aux;
		}
		else
		{

			if (Aux == 0)
				return Escrito;
			else
				return -1;
		}
	}


	return Escrito;
}



int Abre_Conexion_Unix (char *Servicio)
{
	struct sockaddr_un Direccion;
	int Descriptor;

	strcpy (Direccion.sun_path, Servicio);
	Direccion.sun_family = AF_UNIX;

	Descriptor = socket (AF_UNIX, SOCK_STREAM, 0);
	if (Descriptor == -1)
		return -1;


	if (connect (
			Descriptor, 
			(struct sockaddr *)&Direccion, 
			strlen (Direccion.sun_path) + sizeof (Direccion.sun_family)) == -1)
	{
		return -1;
	}
	else
	{
		return Descriptor;
	}
}


int Abre_Conexion_Inet (
	char *Host_Servidor, 
	char *puerto1)
{
	struct sockaddr_in Direccion;
	struct hostent *Host;
	int Descriptor;

	Host = gethostbyname (Host_Servidor);
	if (Host == NULL)
		return -1;

	Direccion.sin_family = AF_INET;
	Direccion.sin_addr.s_addr = ((struct in_addr *)(Host->h_addr))->s_addr;
	Direccion.sin_port = atoi(puerto1);
	
	Descriptor = socket (AF_INET, SOCK_STREAM, 0);
	if (Descriptor == -1)
		return -1;

	if (connect (
			Descriptor, 
			(struct sockaddr *)&Direccion, 
			sizeof (Direccion)) == -1)
	{
		return -1;
	}

	return Descriptor;
}


int main (int argc, char **argv)
{

	int Socket_Con_Servidor;
	int tam=strlen(mensaje);
	char Cadena[503];


	Socket_Con_Servidor = Abre_Conexion_Inet (argv[1], argv[2]);
	if (Socket_Con_Servidor == 1)
	{
		printf ("No puedo establecer conexion con el servidor\n");
		exit (-1);
	}

	Escribe_Socket(Socket_Con_Servidor,"503",tam);





	strcpy (Cadena, mensaje);
	Escribe_Socket (Socket_Con_Servidor, Cadena, 255);


	Lee_Socket (Socket_Con_Servidor, Cadena, 256);


	//printf ("Soy cliente, He recibido : %s\n", Cadena);


	close (Socket_Con_Servidor);
	return 0;
}

