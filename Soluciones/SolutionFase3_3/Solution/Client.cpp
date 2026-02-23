/************************************************
*       Universidad Central de Venezuela        *
*       Facultad de Ciencias                    *
*       Escuela de Computación                  *
*       Comunicación de Datos                   *
*       Laboratorio #3                          *
*                                               *
*       Protocol Stack                          *
*                                               *
*       Client.cpp                              *
*       GDCD/gdcd 2012                          *
*                                               *
*************************************************/


#include "Workstation.h"
#include "Message.h"

/*
 * WARNING Ud debe modificar este archivo para lograr lo que se pide en el laboratorio.
 * WARNING Solo modifique aquellos métodos que lo requieran y puede definir muchos 
 * otros si lo cree conveniente. También puede declarar nuevos atributos.
 */
class Client: public Workstation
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
  
  //Constructor
  Client()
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
      
    }else{ cerr << "Client::config() Error: Error al leer el archivo " << filename << ".\n" 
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
      cerr << "Client::getDataFile() Error: No se pudo abrir el archivo " << filename << endl;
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
  Client *c = new Client();
  c->config("client.conf");
  c->getDataFile("client.data");
  
  // Se habilitan los errores por datos
  c->setEnableErrorData();
  c->setEnableErrorLink();
  
  // Archivos de salida
  ofstream out_filedata, logout;
  out_filedata.open("server.out");
  logout.open("log.out");
  
  bool write = false;        // Indica si se puede escribir o no la data en el archivo de salida
  bool comboBreaker = false; // un C-C-C-Combo breaker para corregir el bug que se tenía
  bool finished = false;     // Indica cuando se recibe FIN
  int cotai = 0;             // Puntero a la última posición de la data enviada para un momento dado
  int typeFrame = 0;         // Tipo de frame
  int tam = 0;
  int j;
  int cantR = 0;             // Cantidad de posiciones para abrir y cerrar la ventana de recepción
  
  int connection = c->initClient(argc, argv);
  cout << "Conectado con el Servidor!" << endl << endl;
  
  /*
   * Se intercambian los mensajes INI, INIACK y ACK
   * antes de comenzar con la transmisión.
   */
  
  while(true)
  {
    // Se crea el mensaje
    tam = c->makeMessage(MAX_DATA_PAYLOAD, cotai);
    cotai += MAX_DATA_PAYLOAD*tam;
    
    // Se abre la ventana de recepción
    c->openWindowR(cantR);
    
    // Se escribe en el log
    logout << "Mensaje Enviado:\t\t\t" << c->msgE->toString(1) << "\n\n";
    
    // Se escribe el estado de las ventanas en el log
    logout << "Ventana Emision:\t\t\t"   << c->writeWindow(c->windowE) << "\n";
    logout << "Ventana Recepcion:\t\t\t" << c->writeWindow(c->windowR) << "\n\n";
    
    // Se envía el mensaje
    c->sendMessagePHY(connection, (char*)c->dataToSend.c_str());
    
    // Si se terminó la conexión y se ha recibido FIN, break!
    if(c->endTrans && c->iveReceivedFIN) break;
    
    // Se recibe un mensaje
    typeFrame = c->receiveMessagePHY(connection, c->buffer);
    
    // Se deserializa la data recibida
    c->msgR->unserialize(c->buffer,1);
    
    j = 0;
    
    switch(typeFrame)
    {
      case FRAME:
	
	// Se escribe en el log
        logout << "Mensaje Recibido:\t\t\t" << c->msgR->toString(1) << "\n\n";
	
	// Se verifica la integridad del mensaje
	if(c->msgR->verifyCRC("101101001",c->buffer))
	{
	  c->retransmit = false;
	  
	  // Si se está recibiendo un ack que no es el esperado se retransmite
	  if(c->msgR->frame->ack != c->ackEspE) c->retransmit = true;
	  else
	  { 
	    // Se abre la ventana de emisión
	    if(!comboBreaker)
	      c->openWindowE(c->backup.size());
	    
	    if(c->endData) comboBreaker = true;
	  }
	
	  c->dataReceived = "";
	  
	  cantR = 0;
	  
	  // Se verifica el payload recibido, si es el esperado se escribe
	  // en el archivo de salida, sino se descarta
	  while(j < (int)c->msgR->payloadTemporal.size())
	  {
	    // Se verifica el id de payload recibido
	    if(c->ackEspR == c->msgR->payloadTemporal[j]->idPayload)
	    { 
	      write = true;
	      c->ackEspR = (c->ackEspR + 1)%4;  // Actualizo de una vez el ack de recepción esperado
	      cantR++;
	    } else write = false;
	    
	    // Si el payload es el esperado se escribe en el archivo de salida
	    if(write) c->dataReceived.append(c->msgR->payloadTemporal[j]->data);
	    
	    j++;
	  }
	  
	  // Se escribe en el archivo de salida
	  out_filedata << c->dataReceived; 
	  c->msgRecv++;
	  write = false;
	  
	  // Se cierra la ventana de recepción
	  c->closeWindowR(cantR);
	  
	}else{
	  // Se pide retransmisión vía el bool retransmit
	  c->msgErr++;
	  c->msgRecv++;
	  if(!comboBreaker) c->retransmit = true;
	  cantR = 0;
	}
	break;
	
      case LOST:
	
	// Se escribe en el log
        logout << "Mensaje Recibido:\t\t\t" << "LOST" << "\n\n";
	
	if(!comboBreaker) c->retransmit = true;
	c->msgLost++;
	cantR = 0;
	
	break;
      case FIN:
	
	// Se escribe en el log
        logout << "Mensaje Recibido:\t\t\t" << c->msgR->toString(1) << "\n\n";
	
	cantR = 0;
	
	c->retransmit = false;
	  
	// Si se está recibiendo un ack que no es el esperado se retransmite
	if(c->msgR->frame->ack != c->ackEspE) c->retransmit = true;
	else
	{
	  if(!comboBreaker)
	      c->openWindowE(c->backup.size());
	  
	  if(c->endData) comboBreaker = true;
	}
	
	// Si ya se terminó de enviar la data, break!
	if(c->endTrans && !c->retransmit) finished = true;
	else c->iveReceivedFIN = true;
	
	break;
    }
    
    // Se escribe el estado de las ventanas en el log
    logout << "Ventana Emision:\t\t\t"   << c->writeWindow(c->windowE) << "\n";
    logout << "Ventana Recepcion:\t\t\t" << c->writeWindow(c->windowR) << "\n\n";
    
    // Se escribe en el log
    logout << "Numero de tramas erroneas actual:\t" << c->msgErr + c->msgLost << "\n***\n\n";
    
    // Si ya se terminó, good bye!
    if(finished) break;
  }
  
  out_filedata.close();
  logout.close();
  
  c->printStatistics();
  c->closeConnection(connection);
  
  cout << "Se terminó la conexión con el Servidor." << endl;
  
  return 0;     // A funny return to zero :D
}