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
      tam = getNPayload(3 - minus);     // Se calcula la cantidad de payload actual a enviar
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
};

/* le supah main */
int main(int argc, char **argv)
{
  
  Server *s = new Server();
  s->config("server.conf");
  s->getDataFile("server.data");
  
  // Se habilitan los errores por datos
  s->setEnableErrorData();
  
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
  bool endClient = false;    // Indica cuando se acaba conexión con un cliente
  int cotai = 0;             // Puntero a la última posición de la data enviada para un momento dado
  int typeFrame = 0;         // Tipo de frame
  int connection = 0;
  int tam = 0;
  int j;
  
  // Se itera por cada cliente
  for(int i = 1; i < argc; i++)
  {
    cout << "Conectando con el  cliente " << i << endl;
    connection = s->initServer(argc,argv,i);
    
    while(true)
    {
      // Se recibe un mensaje
      typeFrame = s->receiveMessagePHY(connection, s->buffer);
      
      // Se deserializa
      s->msgR->unserialize(s->buffer,1);
      
      // Se escribe en el archivo log
      logClients[i-1] << "Mensaje Recibido:\t\t\t" << s->msgR->toString(1) << "\n\n";
      j = 0;
      
      switch(typeFrame)
      {
	case FRAME:
	  
	  // Se verifica la integridad del mensaje recibido
	  if(s->msgR->verifyCRC("101101001",s->buffer))
	  {
	    // Se actualiza el MAC destino cuando se responda al cliente
	    s->msgE->frame->macDestination = s->msgR->frame->macSource;
	    
	    s->retransmit = false;
	    
	    // Si se está recibiendo un ack que no es el esperado se retransmite
	    if(s->msgR->frame->ack != s->ackEspE) s->retransmit = true;
	  
	    s->dataReceived = "";
	    
	    // Se verifica el payload recibido, si es el esperado se escribe
	    // en el archivo de salida, sino se descarta
	    while(j < (int)s->msgR->payloadTemporal.size())
	    {
	      // Se verifica el id de payload recibido
	      if(s->ackEspR == s->msgR->payloadTemporal[j]->idPayload)
	      {
		write = true;
		s->ackEspR = (s->ackEspR + 1)%4;   // Actualizo de una vez el ack de recepción esperad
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
	    
	  }
	  else
	  {
	    // Se pide retransmisión vía el bool retransmit
	    s->retransmit = true;
	    s->msgErr++;
	    s->msgRecv++;
	  }
	  
	  break;
	case LOST: cout << "LOST" << endl; break;
	case FIN:
	  // Si ya se terminó de enviar la data, break!
	  if(s->endTrans) endClient = true;
	  else s->iveReceivedFIN = true;
	  break;
      }
      
      // Si ya se terminó, good bye client!
      if(endClient) break;
      
      // Se crea el mensaje
      tam = s->makeMessage(MAX_DATA_PAYLOAD, cotai);
      cotai += MAX_DATA_PAYLOAD*tam;
      
      // Se escribe en el log
      logClients[i-1] << "Mensaje Enviado:\t\t\t" << s->msgE->toString(1) << "\n\n";
      
      // Se envía el mensaje
      s->sendMessagePHY(connection, (char*)s->dataToSend.c_str());
      
      // Se escribe en el log
      logClients[i-1] << "Numero de tramas erroneas actual:\t" << s->msgErr << "\n***\n\n";
      
      // Si ya se terminó de enviar y ya se recibió fin, break!
      if(s->endTrans && s->iveReceivedFIN) break;
    }
    
    s->printStatistics();
    outFilesClients[i-1].close();
    s->closeConnection(connection);
    
    // Se reinicializan todas variables globales usadas para conectarse con el próximo cliente
    s->endData = s->endTrans = s->iveReceivedFIN = endClient = false;
    s->retransmit = false;
    s->msgE->frame->ack = s->idPay = s->ackEspR = s->ackEspE = 0;
    s->msgRecv = s->msgSent = s->msgErr = cotai = 0;
    
    if(!s->backup.empty()) s->backup.clear();
    
    cout << "Se terminó la conexión con el cliente " << i << endl << endl;
  }
  
  cout << "Se terminó el Servidor" << endl;
  
  return 0;
}