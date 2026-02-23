/************************************************
*       Universidad Central de Venezuela        *
*       Facultad de Ciencias                    *
*       Escuela de Computación                  *
*       Comunicación de Datos                   *
*       Laboratorio #3                          *
*                                               *
*       Protocol Stack                          *
*                                               *
*       Channel.h                               *
*       GDCD/gdcd 2012                          *
*                                               *
*************************************************/

/********** WARNING NO MODIFICAR ESTE ARCHIVO ***********/

/*
 * Define todas las características necesarias para poder establecer una conexión local o remota
 * entre dos entes (cliente-servidor). Simula la capa Física del modelo TCP/IP
 */

#ifndef _CHANNEL_H_
#define _CHANNEL_H_

#include <iostream>
#include <string>
#include <string.h>

#include <sys/types.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/time.h>
#include <netdb.h>
#include <arpa/inet.h>

#include "utilities.h"

#define NUM_BITS_DEFAULT 1200         //Número máximo de bits del mensaje que soporta el medio. (Default)

/* Tipos de Frame */
#define LOST    0
#define FRAME   1
#define FIN     2

using namespace std;

/*
 * Clase Channel que contiene todas las características y funcionalidades que permiten
 * la simulación del medio físico.
 * WARNING NO MODIFICAR ESTA CLASE.
 */
class Channel
{
public:
  bool enableErrorLink;               //Permite habilitar los errores por enlace
  bool enableErrorData;               //Permite habilitar los errores por corrupción de datos
  int linkErrorRate;                  //Tasa de errores por enlace
  int dataErrorRate;                  //Tasa de errores por corrupción de datos
  int client_desc, server_desc;       //Descriptores;
  int numbits;                        //Cantidad máxima de bits que se transmiten/reciben
  char* buffer;                       //Buffer de recepción y envío de data
  struct sockaddr_in server;          //Estructura para el socket del servidor
  struct sockaddr_in client;          //Estructura para el socket del cliente
  long idum;                          //Para el rand1
  
  
  /*
   * Inicializa el canal físico
   */
  void initChannel()
  {
    numbits = NUM_BITS_DEFAULT;
    buffer = (char*) malloc(sizeof(char)*numbits);
    memset(buffer, 0x00, numbits);
    client_desc = server_desc = 0;
    enableErrorLink = enableErrorData = false;
    linkErrorRate = dataErrorRate = 0;
    idum = rand()*getpid() + 1;
  }
  
  /*
   * Inicializa el canal físico
   */
  void initChannel(int numBits)
  {
    numbits = numBits;
    buffer = (char*) malloc(sizeof(char)*numbits);
    memset(buffer, 0x00, numbits);
    client_desc = server_desc = 0;
    enableErrorLink = enableErrorData = false;
    linkErrorRate = dataErrorRate = 0;
    idum = rand()*getpid() + 1;
  }
  
  /*
   * Constructor 1
   */
  Channel()
  {
    initChannel();
  }
  
  /*
   * Constructor 2
   */
  Channel(int numBits)
  {
    initChannel(numBits);
  }
  
  /*
   * Destructor
   */
  ~Channel()
  {
    free(buffer);
  }
  
  /*
   * Permite enviar un mensaje por el canal físico
   */
  void sendMessagePHY(int connection, char sending[])
  {
    send(connection, sending, strlen(sending), 0);
  }
  
  /*
   * Permite recibir un mensaje del medio físico.
   */
  int receiveMessagePHY(int connection, char receiving[])
  {
    int num_bits, random;
    
    if((num_bits = recv(connection, receiving, numbits, 0)) == -1)
    {
      cerr << "Channel::receiveMessagePHY() Error: Error al recibir. Saliendo del programa."<<endl;
      exit(-1);
    }
    
    receiving[num_bits] = '\0';
    
    if(numbits > 100)
    {
      string str = "";
      for(int i = 96; i < 104; i++)
      {
	str.append(1,receiving[i]);
      }
      if(str.compare("11111111") == 0) return FIN;
    }
    
    if(numbits == 520 || numbits == 7687 || numbits == 1016)
    {
      string str = "";
      for(int i = 256; i < 264; i++)
      {
	str.append(1,receiving[i]);
      }
      if(str.compare("00010001") != 0) return FRAME;
    }
    
    if(enableErrorLink)
      if((random = rand1(&idum)*100) < linkErrorRate)
	return LOST;
    
    if(enableErrorData)
    {
      if((random = rand1(&idum)*100) < dataErrorRate)
      {
	int pos = rand1(&idum)*num_bits;
	if(receiving[pos] == '0') receiving[pos] = '1'; else receiving[pos] = '0';
      }
    }
    
    return FRAME;
  }
  
  /*
   * Habilita los errores de datos [corrupción]
   */
  void setEnableErrorData(){ enableErrorData = true; }
  
  /*
   * Habilita los errores de enlace [pérdida]
   */
  void setEnableErrorLink(){ enableErrorLink = true; }
  
  /*
   * Deshabilita los errores de datos [corrupción]
   */
  void setDisableErrorData(){ enableErrorData = false; }
  
  /*
   * Deshabilita los errores de enlace [pérdida]
   */
  void setDisableErrorLink(){ enableErrorLink = false; }
  
  /*
   * Cierra la conexión con el medio físico
   */
  void closeConnection(int connection){ close(connection); }
  
};


#endif

