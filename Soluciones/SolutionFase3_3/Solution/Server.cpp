/************************************************
*       Universidad Central de Venezuela        *
*       Facultad de Ciencias                    *
*       Escuela de Computación                  *
*       Comunicación de Datos                   *
*       Laboratorio #3                          *
*                                               *
*       Protocol Stack                          *
*                                               *
*       Server.cpp                              *
*       GDCD/gdcd 2012                          *
*                                               *
*************************************************/


#include "Workstation.h"
#include "Message.h"

/*
 * WARNING Ud debe modificar este archivo para lograr lo que se pide en el laboratorio.
 * WARNING Solo modifique aquellos métodos que lo requieran y puede definir muchos otros si lo cree conveniente.
 */

class Server: public Workstation
{
public:
  Message *msg;              // Instancia de Message a usar el cliente [puede crear mas si cree conveniente]
  string datafile;           // Puede pre-almacenar los datos del .data en este string
  string dataReceived;       // Datos recibidos
  string dataToSend;         // Datos a enviar
  bool endData;              // Indica si se terminó de enviar todos los datos
  bool endTrans;             // Indica si ya se desea terminar la transmisión
  bool iveReceivedFIN;       // Indica si se ha recibido un FIN del otro ente
  bool retransmit;           // Indica si se debe retransmitir o no
  long idum;                 // Para el rand1
  int idPay;                 // Para setear el ID de los payloads a enviarse
  int ackEspE;               // ACK esperado de emisión
  int ackEspR;               // ACK esperado de recepción [qué se espera recibir]
  int typeBackup;            // Backup del type de frame para el caso borde que se envío un mensaje FIN
                             // y después hay que retransmitir
  vector<Payload*> backup;   // Backup del payload para la retransmisión.
  
  string windowE;            // Ventana de emisión
  string windowR;            // Ventana de recepción
  
  // Enteros a utilizar para el cambio de las ventanas
  int limiE;
  int limsE;
  int confE;
  int limiR;
  int limsR;
  int confR;
  
  Message *msgE;             // Mensaje a enviar [serialize]
  Message *msgR;             // Mensaje a recibir [unserialize]
  
  // Constructor
  Server()
  {
    initChannel();        //La llamada de este método tiene que estar en el constructor
    msg = new Message();
    msgE = new Message();
    msgR = new Message();
    
    srand(time(NULL));
    idum = rand()*getpid() + 1;
    
    idPay = ackEspE = ackEspR = typeBackup = 0;
    iveReceivedFIN = endData = endTrans = retransmit = false;
    
    limiE = limiR = 0;
    limsE = limsR = 6;
    confE = confR = -1;
    windowE = windowR = "[0 1 2]3 0 1 2 3 0 1 2 3 0 1 2 3 ";
  }
  
  /*
   * Configura el cliente con los parametros especificados en client.ini
   * WARNING ¡Debe desarrollar esta función!
   */
  void config(string filename)
  {
    ifstream infile(filename.c_str(), ifstream::in);
    string data;
    
    if(infile.good())
    {
      infile >> data;
      
      msgE->frame->macDestination = strtok((char*)data.c_str(),"|");
      msgE->frame->macSource      = strtok(NULL,"|");
      typeBackup                  = atoi(strtok(NULL,"|"));
      
      msgE->packet->timeToLive    = atoi(strtok(NULL,"|"));
      msgE->packet->id            = atoi(strtok(NULL,"|"));
      msgE->packet->protocol      = atoi(strtok(NULL,"|"));
      msgE->packet->ipDestination = strtok(NULL,"|");
      msgE->packet->ipSource      = strtok(NULL,"|");
      
      msgE->segment->portDestination = atoi(strtok(NULL,"|"));
      msgE->segment->portSource      = atoi(strtok(NULL,"|"));
      
    }else{ cerr << "Server::config() Error: Error al leer el archivo " << filename << ".\n" 
                << "Saliendo del programa..." << endl; exit(-1);
    }
  }
  
  /*
   * Obtiene los datos en el archivo de entrada y los pre-almacena
   */
  void getDataFile(string filename)
  {
    ifstream in_datafile;
    int length;
    char *dataf;
    
    in_datafile.open(filename.c_str(), ios::in);
    
    if(in_datafile.good())
    {
      in_datafile.seekg (0, ios::end);
      length = in_datafile.tellg();
      in_datafile.seekg (0, ios::beg);
      
      dataf = new char[length];
      in_datafile.read(dataf, length);
      
      datafile = dataf;
      delete[] dataf;
      
      in_datafile.close();
      
    }else{
      cerr << "Server::getDataFile() Error: No se pudo abrir el archivo " << filename << endl;
      exit(-1);
    }
  }
  
  /*
   * Crea el nuevo mensaje a enviar según los datos de entrada.
   * Puede modificar que parámtros recibe y que retorna si lo desea.
   * 
   * WARNING Debe desarrollar esta función!
   */
  int makeMessage(int n, int cotai)
  {
    dataToSend = "";         // Data a enviar
    string token = "";       // Tokens a tomar de la data de entrada por cada Payload a enviar
    int tam = 0;
    int limit = 0;
    int i = 0;
    int minus = 0;
    
    // Se limpia la carga anterior de payload
    if(!msgE->payloadTemporal.empty()) msgE->payloadTemporal.clear();
    
    // Si se tiene que retransmitir se toma el tamaño del backup
    // para verificar qué cantidad de data extra se puede agregar
    // en la retransmisión
    if(retransmit) minus = backup.size();
    
    // Si aun no se ha terminado la data o se tiene que retransmitir
    if(!endData || retransmit)
    {
      tam = getNPayload(MAX_NUM_PAYLOAD - minus);     // Se calcula la cantidad de payload actual a enviar
      limit = n*tam;                    // Se determina el límite de data a tomar
      
      // Si se tiene que retransmitir, se asigna el backup al payload temporal
      if(retransmit) msgE->payloadTemporal = backup;
      
      // Se toma la data que se vaya a enviar
      while(i < tam && !endData)
      {
	if((cotai+n) > datafile.length()){ 
	  n = datafile.length() - cotai;
	  endData = true;
	}
	token = datafile.substr(cotai,n);
	
	// Se agrega cada Payload nuevo por cada data a enviar segun lo retornado en getNPayload()
	msgE->payloadTemporal.push_back(new Payload(idPay,token));
	
	// Se actualiza el idPay para el próximo payload a agregar
	idPay = (idPay + 1)%4;
	cotai += n;
	i++;
      }
      
      // Se hace backup
      backup = msgE->payloadTemporal;
      
      // Se actualiza el ack esperado de emisión
      if(!msgE->payloadTemporal.empty())
	ackEspE = idPay;
	//ackEspE = (msgE->payloadTemporal[msgE->payloadTemporal.size() - 1]->idPayload + 1)%4;
      
      // Se indica el próximo payload esperado
      msgE->frame->ack = ackEspR;
      
      // Se actualiza el tamaño
      msgE->frame->size = msgE->payloadTemporal.size()*31;
      
      // Se setea el tipo
      msgE->frame->type = typeBackup;
      
      // Se serializa el Message para obtener su representación binaria
      dataToSend = msgE->serialize(1);
      
      msgSent++;
      
      if(tam < 0) tam = 0;
      
      // Se cierra la ventana de emisión
      if(endData) closeWindowE(i);
      else closeWindowE(tam);
      
    }
    else
    {
      msgE->frame->type = 255;            // Se indica el FIN
      msgE->frame->ack = ackEspR;         // Se indica el próximo payload esperado
      msgE->frame->size = 0;              // Se actualiza el tamaño
      dataToSend = msgE->serialize(1);    // Se serializa el Message para obtener su representación binaria
      endTrans = true;
    }
    
    return tam;
  }
  
  /*
   * Retorna un número aleatorio entre 1 y la máxima cantidad de data que
   * se puede enviar en un momento dado
   */
  int getNPayload(int sizeOpenWindow)
  {
    if(sizeOpenWindow == 0) return 0;
    if(sizeOpenWindow == 1) return 1; 
    return (rand1(&idum)*sizeOpenWindow + 1);
  }
  
  /*
   * Abre la ventana de emisión
   */
  void openWindowE(int amount)
  {
    if(amount)
    {
      if((confE + amount*2)%32 == limiE)
      {
	windowE[confE] = ' ';
	confE = -1;
      }else{
	windowE[confE] = ' ';
	confE = (confE + amount*2)%32;
      }
      
      windowE[limsE] = ' ';
      if(limiE == limsE) windowE[limiE] = '[';
      
      limsE = (limsE + amount*2)%32;
      windowE[limsE] = ']';
      
      if(confE != -1) windowE[confE] = '/';
      
    }else return;
  }
  
  /*
   * Cierra la ventana de emisión
   */
  void closeWindowE(int amount)
  {
    if(amount)
    {
      if((limiE + amount*2)%32 == limsE)
      {
	windowE[limiE] = ' ';
	if(confE == -1) confE = limiE;
	limiE = limsE;
	windowE[limiE] = '?';
	windowE[confE] = '/';
	
      }else{
	if(confE == -1) confE = limiE;
	windowE[limiE] = ' ';
	windowE[confE] = '/';
	limiE = (limiE + amount*2)%32;
	windowE[limiE] = '[';
      }
    }else return;
  }
  
  /*
   * Abre la ventana de recepción
   */
  void openWindowR(int amount)
  {
    if(amount)
    {
      if((confR + amount*2)%32 == limiR)
      {
	windowR[confR] = ' ';
	confR = -1;
      }else{
	windowR[confR] = ' ';
	confR = (confR + amount*2)%32;
      }
      
      windowR[limsR] = ' ';
      if(limiR == limsR) windowR[limiR] = '[';
      
      limsR = (limsR + amount*2)%32;
      windowR[limsR] = ']';
      
      if(confR != -1) windowR[confR] = '/';
      
    }else return;
  }
  
  /*
   * Cierra la ventana de recepción
   */
  void closeWindowR(int amount)
  {
    if(amount)
    {
      if((limiR + amount*2)%32 == limsR)
      {
	windowR[limiR] = ' ';
	if(confR == -1) confR = limiR;
	limiR = limsR;
	windowR[limiR] = '?';
	windowR[confR] = '/';
	
      }else{
	if(confR == -1) confR = limiR;
	windowR[limiR] = ' ';
	windowR[confR] = '/';
	limiR = (limiR + amount*2)%32;
	windowR[limiR] = '[';
      }
    }else return;
  }
  
  /*
   * Método [admito que inutil] para escribir el estado de la ventana
   */
  string writeWindow(string window)
  {
    string windowRes = "";
    
    for(int i = 0; i < (int)window.size(); i++)
    {
      if(window[i] == '?') windowRes += "[]";
      else windowRes += window[i];
    }
    
    return windowRes;
  }
};

/* le supah main */
int main(int argc, char **argv)
{
  
  Server *s = new Server();
  s->config("server.conf");
  s->getDataFile("server.data");
  
  // Se habilitan los errores por datos
  s->setEnableErrorData();
  s->setEnableErrorLink();
  
  // Archivos de salida
  ofstream outFilesClients[argc-1];
  ofstream logClients[argc-1];
  char nameOutFile[256];
  
  for(int i = 0; i < (argc-1); i++)
  {
    sprintf(nameOutFile, "client%d.out", (i+1));
    outFilesClients[i].open(nameOutFile, ofstream::out);
    sprintf(nameOutFile, "log%d.out", (i+1));
    logClients[i].open(nameOutFile, ofstream::out);
  }
  
  bool write = false;        // Indica si se puede escribir o no la data en el archivo de salida
  bool comboBreaker = false; // un C-C-C-Combo breaker para corregir el bug que se tenía
  bool endClient = false;    // Indica cuando se acaba conexión con un cliente
  int cotai = 0;             // Puntero a la última posición de la data enviada para un momento dado
  int typeFrame = 0;         // Tipo de frame
  int connection = 0;
  int tam = 0;
  int j;
  int cantR = 0;             // Cantidad de posiciones para abrir y cerrar la ventana de recepción
  
  // Se itera por cada cliente
  for(int i = 1; i < argc; i++)
  {
    cout << "Conectando con el  cliente " << i << endl;
    connection = s->initServer(argc,argv,i);
    
    /*
     * Se intercambian los mensajes INI, INIACK y ACK
     * antes de comenzar con la transmisión.
     */
    
    while(true)
    {
      // Se recibe un mensaje
      typeFrame = s->receiveMessagePHY(connection, s->buffer);
      
      // Se deserializa
      s->msgR->unserialize(s->buffer,1);
      
      
      j = 0;
      
      switch(typeFrame)
      {
	case FRAME:
	  
	  // Se escribe en el archivo log
	  logClients[i-1] << "Mensaje Recibido:\t\t\t" << s->msgR->toString(1) << "\n\n";
	  
	  // Se verifica la integridad del mensaje recibido
	  if(s->msgR->verifyCRC("101101001",s->buffer))
	  {
	    // Se actualiza el MAC destino cuando se responda al cliente
	    s->msgE->frame->macDestination = s->msgR->frame->macSource;
	    
	    s->retransmit = false;
	    
	    // Si se está recibiendo un ack que no es el esperado se retransmite
	    if(s->msgR->frame->ack != s->ackEspE) s->retransmit = true;
	    else
	    {
	      // Se abre la ventana de emisión
	      if(!comboBreaker)
		s->openWindowE(s->backup.size());
	      
	      if(s->endData) comboBreaker = true;
	    }
	  
	    s->dataReceived = "";
	    
	    // Se verifica el payload recibido, si es el esperado se escribe
	    // en el archivo de salida, sino se descarta
	    while(j < (int)s->msgR->payloadTemporal.size())
	    {
	      // Se verifica el id de payload recibido
	      if(s->ackEspR == s->msgR->payloadTemporal[j]->idPayload)
	      {
		write = true;
		s->ackEspR = (s->ackEspR + 1)%4;   // Actualizo de una vez el ack de recepción esperado
		cantR++;
	      }
	      else write = false;
	      
	      // Si el payload es el esperado se escribe en el archivo de salida
	      if(write) s->dataReceived.append(s->msgR->payloadTemporal[j]->data);
	      j++;
	    }
	    
	    // Se escribe en el archivo de salida
	    outFilesClients[i-1] << s->dataReceived; 
	    s->msgRecv++; 
	    write = false;
	    
	    // Se cierra la ventana de recepción
	    s->closeWindowR(cantR);
	    
	  }
	  else
	  {
	    // Se pide retransmisión vía el bool retransmit
	    if(!comboBreaker) s->retransmit = true;
	    s->msgErr++;
	    s->msgRecv++;
	    
	    cantR = 0;
	  }
	  
	  break;
	case LOST:
	  
	  // Se escribe en el archivo log
	  logClients[i-1] << "Mensaje Recibido:\t\t\t" << "LOST" << "\n\n";
	  
	  if(!comboBreaker) s->retransmit = true;
	  s->msgLost++;
	  
	  cantR = 0;
	  
	  break;
	case FIN:
	  
	  // Se escribe en el archivo log
	  logClients[i-1] << "Mensaje Recibido:\t\t\t" << s->msgR->toString(1) << "\n\n";
	  
	  cantR = 0;
	  
	  s->retransmit = false;
	  
	  // Si se está recibiendo un ack que no es el esperado se retransmite
	  if(s->msgR->frame->ack != s->ackEspE) s->retransmit = true;
	  else
	  {
	    if(!comboBreaker)
	      s->openWindowE(s->backup.size());
	    
	    if(s->endData) comboBreaker = true;
	  }
	  
	  // Si ya se terminó de enviar la data, break!
	  if(s->endTrans && !s->retransmit) endClient = true;
	  else s->iveReceivedFIN = true;
	  break;
      }
      
      // Se escribe el estado de las ventanas en el log
      logClients[i-1] << "Ventana Emision:\t\t\t"   << s->writeWindow(s->windowE) << "\n";
      logClients[i-1] << "Ventana Recepcion:\t\t\t" << s->writeWindow(s->windowR) << "\n\n";
      
      // Se crea el mensaje
      tam = s->makeMessage(MAX_DATA_PAYLOAD, cotai);
      cotai += MAX_DATA_PAYLOAD*tam;
      
      // Se abre la ventana de recepción
      s->openWindowR(cantR);
      
      // Se escribe en el log
      logClients[i-1] << "Mensaje Enviado:\t\t\t" << s->msgE->toString(1) << "\n\n";
      
      // Se escribe el estado de las ventanas en el log
      logClients[i-1] << "Ventana Emision:\t\t\t"   << s->writeWindow(s->windowE) << "\n";
      logClients[i-1] << "Ventana Recepcion:\t\t\t" << s->writeWindow(s->windowR) << "\n\n";
      
      // Se envía el mensaje
      s->sendMessagePHY(connection, (char*)s->dataToSend.c_str());
      
      // Se escribe en el log
      logClients[i-1] << "Numero de tramas erroneas actual:\t" << s->msgErr + s->msgLost << "\n***\n\n";
      
      // Si ya se terminó, good bye client!
      if(endClient) break;
      
      // Si ya se terminó de enviar y ya se recibió fin, break!
      if(s->endTrans && s->iveReceivedFIN) break;
    }
    
    s->printStatistics();
    outFilesClients[i-1].close();
    s->closeConnection(connection);
    
    // Se reinicializan todas variables globales usadas para conectarse con el próximo cliente
    s->endData = s->endTrans = s->iveReceivedFIN = endClient = false;
    s->retransmit = comboBreaker = false;
    s->msgE->frame->ack = s->idPay = s->ackEspR = s->ackEspE = 0;
    s->msgRecv = s->msgSent = s->msgErr = cotai = cantR = 0;
    
    s->limiE = s->limiR = 0;
    s->limsE = s->limsR = 6;
    s->confE = s->confR = -1;
    s->windowE = s->windowR = "[0 1 2]3 0 1 2 3 0 1 2 3 0 1 2 3 ";
    
    if(!s->backup.empty()) s->backup.clear();
    
    cout << "Se terminó la conexión con el cliente " << i << endl << endl;
  }
  
  cout << "Se terminó el Servidor" << endl;
  
  return 0;
}