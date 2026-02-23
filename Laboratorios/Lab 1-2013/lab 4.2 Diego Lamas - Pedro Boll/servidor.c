

#include <string.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <errno.h>
#include <stdio.h>


struct sockaddr_in Direccion;
struct sockaddr Cliente;
socklen_t Longitud_Cliente;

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


int Abre_Socket_Unix (char *Servicio)
{
	struct sockaddr_un Direccion;
	int Descriptor;

	Descriptor = socket (AF_UNIX, SOCK_STREAM, 0);
	if (Descriptor == -1)
	 	return -1;


	strcpy (Direccion.sun_path, Servicio);
	Direccion.sun_family = AF_UNIX;

	if (bind (
			Descriptor, 
			(struct sockaddr *)&Direccion, 
			strlen (Direccion.sun_path) + sizeof (Direccion.sun_family)) == -1)
	{

		close (Descriptor);
		return -1;
	}


	if (listen (Descriptor, 1) == -1)
	{
		close (Descriptor);
		return -1;
	}

	return Descriptor;
}


int Acepta_Conexion_Cliente (int Descriptor)
{
	socklen_t Longitud_Cliente;
	struct sockaddr Cliente;
	int Hijo;

	Longitud_Cliente = sizeof (Cliente);
	Hijo = accept (Descriptor, &Cliente, &Longitud_Cliente);
	if (Hijo == -1)
		return -1;


	return Hijo;
}


int Abre_Socket_Inet (int puerto1)
{
	int Descriptor;

	Descriptor = socket (AF_INET, SOCK_STREAM, 0);
	if (Descriptor == -1)
	 	return -1;

	Direccion.sin_family = AF_INET;
	Direccion.sin_port = puerto1;
	Direccion.sin_addr.s_addr =INADDR_ANY;
	if (bind (
			Descriptor, 
			(struct sockaddr *)&Direccion, 
			sizeof (Direccion)) == -1)
	{
		close (Descriptor);
		return -1;
	}

	if (listen (Descriptor, 1) == -1)
	{
		close (Descriptor);
		return -1;
	}


	return Descriptor;
}


int main (int argc, char **argv)
{

	int Socket_Servidor;
	int Socket_Cliente;
	char Cadena[256];
	char num[10];
	int lon_men;

	
	Socket_Servidor = Abre_Socket_Inet (atoi(argv[1]));
	if (Socket_Servidor == -1)
	{
		printf ("No se puede abrir socket servidor\n");
		exit (-1);
	}


	Socket_Cliente = Acepta_Conexion_Cliente (Socket_Servidor);
	if (Socket_Servidor == -1)
	{
		printf ("No se puede abrir socket de cliente\n");
		exit (-1);
	}

	Lee_Socket(Socket_Cliente, num, 10);
	lon_men=atoi(num);
	char cadena_final[lon_men];
	//while (lon_men>0)
	//{
		Lee_Socket (Socket_Cliente, Cadena, 255);
		//lon_men=lon_men-255;
		//strcat(cadena_final,Cadena);
		//strcpy (Cadena, "");
		Escribe_Socket (Socket_Cliente, "ACK 0",6);
	//}
	printf ("Soy Servior, he recibido : %s\n", Cadena);
	close (Socket_Cliente);
	
	close (Socket_Servidor);
	return 0;
}

