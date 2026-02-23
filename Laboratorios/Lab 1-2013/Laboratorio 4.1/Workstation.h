/************************************************
*       Universidad Central de Venezuela        *
*       Facultad de Ciencias                    *
*       Escuela de Computación                  *
*       Comunicación de Datos                   *
*       Laboratorio #4                          *
*                                               *
*       Protocol Stack                          *
*                                               *
*       Workstation.h                           *
*       GDCD/gdcd 2013                          *
*                                               *
*************************************************/

/********** WARNING NO MODIFICAR ESTE ARCHIVO ***********/

#ifndef _WORKSTATION_H_
#define _WORKSTATION_H_

#include "Channel.h"

/* Clase Workstation: Define las características de los entes a participar en la comunicación.
 * initClient(int,char**): Solo será invocado por los entes clientes en la comunicación.
 * initServer(int,char**,int): Solo será invocado por el servidor.
 * Los parámetros argc y argv deben contener los valores correctos para la inicialización de cada ente.
 */
class Workstation: public Channel
{
public:
  
  int msgSent;      //Cantidad de mensajes enviados [estadisticas]
  int msgRecv;      //Cantidad de mensajes recibidos [estadisticas]
  int msgLost;      //Cantidad de mensajes perdidos [estadisticas]
  int msgErr;       //Cantidad de mensajes que presentaron corrupción en los datos [estadísticas]
  
  //Constructor
  Workstation()
  {
    msgRecv = msgSent = msgLost = 0;
    Channel();
  }
  
  //Destructor
  ~Workstation(){ }
  
  //Inicializa un cliente.
  int initClient(int argc, char *argv[])
  {
    
    if (argc != 2)
    {
      cerr << "Workstation::initClient() Error: Por favor use " << argv[0] << "<puerto_local>" << endl << "Saliendo del programa..." << endl;
      exit(-1);
    }
    
    /* Ahora la llamada a socket() 
     * - Parametro AF_INET indica que la familia es IPv4
     * - SOCK_STREAM indica que se utiliza una conexión TCP
     * - server_desc es el descriptor del servidor
     */
    if ((server_desc = socket(AF_INET, SOCK_STREAM, 0)) == -1 )
    { 
      cerr << "Workstation::initClient() Error: socket() error.\nSaliendo del programa..." << endl;
      exit(-1);
    }
    
    server.sin_family = AF_INET;               /* Se asigna la familia */
    server.sin_port = htons(atoi(argv[1]));    /* Se coloca el puerto en una representación adecuada */
    server.sin_addr.s_addr = INADDR_ANY;       /* INADDR_ANY coloca automáticamente una dirección IP */
    bzero(&(server.sin_zero),8);               /* Rellena con ceros */
    
    /* Ahora la llamada a bind() 
     * Establece la conexión con la configuración especificada anteriormente
     */
    if(bind(server_desc,(struct sockaddr*)&server,sizeof(struct sockaddr)) == -1)
    {
      cerr << "Workstation::initClient() Error: bind() error. El puerto " << argv[1] 
           << " está siendo utilizado por otro proceso.\nSaliendo del programa..." << endl;
      exit(-1);
    }
    
    cout << "Esperando conexión con el servidor..." << endl;
    
    /* Ahora se llama a listen().
     * Escuchando por conexiones, la ejecución se detiene aquí hasta que la conexión con el servidor llegue.
     */
    if(listen(server_desc, numbits) == -1)
    {
      cerr << "Workstation::initClient() Error: listen() error.\nSaliendo del programa..." << endl;
      exit(-1);
    }
    
    socklen_t s = sizeof(struct sockaddr_in);
    
    /* Por último la llamada a accept() aceptando la conexión con el servidor. */
    if ((client_desc = accept(server_desc,(struct sockaddr *)&client, &s)) == -1)
    {
      cerr << "Workstation::initClient() Error: accept() error.\nSaliendo del programa..." << endl;
      exit(-1);
    }
    
    cout << "¡Canal establecido :D!" << endl;
    
    /* initialize statistics & error variables */
    msgLost = msgRecv = msgSent = 0;
    linkErrorRate = 15;
    dataErrorRate = 15;
    
    /* Se retorna el descriptor que identifica la conexión del cliente con el medio de transmisión */
    return client_desc;
  }
  
  /* Inicializa el servidor */
  int initServer(int argc, char *argv[], int id_c)
  {
    
    if (argc < 2)
    {       
      cerr << "Workstation::initServer() Error: Por favor use: " << argv[0] 
           << "<ip_remota_1> <puerto_remoto_1> ... <ip_remota_n> <puerto_remoto_n>\nSaliendo del programa..." << endl; 
      exit(-1);
    }
    
    /* Ahora la llamada a socket() 
     * - Parametro AF_INET indica que la familia es IPv4
     * - SOCK_STREAM indica que se utiliza una conexión TCP
     * - server_desc es el descriptor del servidor
     */
    if ((server_desc = socket(AF_INET, SOCK_STREAM, 0)) == -1)
    {
      cerr << "Workstation::initServer() Error: socket() error.\nSaliendo del programa..." << endl;
      exit(-1);
    }
    
    server.sin_family = AF_INET;                /* Configura la familia */
    server.sin_port = htons(atoi(argv[id_c]));  /* Configura el puerto en una representación adecuada */
    inet_aton("127.0.0.1", &(server.sin_addr)); /* Coloca la dirección IP */
    bzero(&(server.sin_zero),8);                /* Rellena con ceros */
    
    /* Ahora se llama a connect(). Establece la conexión con un cliente */
    if(connect(server_desc, (struct sockaddr *)&server,sizeof(struct sockaddr)) == -1)
    {
      printf("ERROR: Error en connect()...\nSaliendo del programa...\n");
      cerr << "Workstation::initServer() Error: connect() error.\nSaliendo del programa..." << endl;
      exit(-1);
    }else printf("Conectado exitosamente!\n");
    
    /* initialize statistics & error variables */
    msgLost = msgRecv = msgSent = 0;
    linkErrorRate = 15;
    dataErrorRate = 15;
    
    /* Se retorna el descriptor que identifica la conexión del servidor con el medio de transmisión */
    return server_desc;
  }
  
  /*
   * Muestra las estadísticas asociadas al ente quien lo invoca!
   */
  void printStatistics()
  {
    cout << "***** Statistics *****" << endl
         << "msgSent = " << msgSent  << endl
         << "msgRecv = " << msgRecv  << endl
         << "msgLost = " << msgLost  << endl
         << "msgErr  = " << msgErr   << endl
         << "**********************" << endl;
  }
  
  /*
   * Modifica el valor de la tasa de errores de datos [corrupción]
   */
  void setDataErrorRate(int rate)
  {
    if(rate) dataErrorRate = rate;
  }
  
  /*
   * Modifica el valor de la tasa de errores de enlace [pérdida]
   */
  void setLinkErrorRate(int rate)
  {
    if(rate) linkErrorRate = rate;
  }
  
  /*
   * Carga la configuración de cada ente
   */
  void config(string filename);
};

#endif
