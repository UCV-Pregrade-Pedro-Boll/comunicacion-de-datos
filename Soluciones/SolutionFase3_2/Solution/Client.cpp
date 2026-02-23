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
  Client *c = new Client();
  c->config("client.conf");
  c->getDataFile("client.data");
  
  // Se habilitan los errores por datos
  c->setEnableErrorData();
  
  // Archivos de salida
  ofstream out_filedata, logout;
  out_filedata.open("server.out");
  logout.open("log.out");
  
  bool write = false;        // Indica si se puede escribir o no la data en el archivo de salida
  bool finished = false;     // Indica cuando se recibe FIN
  int cotai = 0;             // Puntero a la última posición de la data enviada para un momento dado
  int typeFrame = 0;         // Tipo de frame
  int tam = 0;
  int j;
  
  int connection = c->initClient(argc, argv);
  cout << "Conectado con el Servidor!" << endl << endl;
   
  while(true)
  {
    // Se crea el mensaje
    tam = c->makeMessage(MAX_DATA_PAYLOAD, cotai);
    cotai += MAX_DATA_PAYLOAD*tam;
    
    // Se escribe en el log
    logout << "Mensaje Enviado:\t\t\t" << c->msgE->toString(1) << "\n\n";
    
    // Se envía el mensaje
    c->sendMessagePHY(connection, (char*)c->dataToSend.c_str());
    
    // Si se terminó la conexión y se ha recibido FIn, break!
    if(c->endTrans && c->iveReceivedFIN) break;
    
    // Se recibe un mensaje
    typeFrame = c->receiveMessagePHY(connection, c->buffer);
    
    // Se deserializa la data recibida
    c->msgR->unserialize(c->buffer,1);
    
    // Se escribe en el log
    logout << "Mensaje Recibido:\t\t\t" << c->msgR->toString(1) << "\n\n";
    j = 0;
    
    switch(typeFrame)
    {
      case FRAME:
	
	// Se verifica la integridad del mensaje
	if(c->msgR->verifyCRC("101101001",c->buffer))
	{
	  c->retransmit = false;
	  
	  // Si se está recibiendo un ack que no es el esperado se retransmite
	  if(c->msgR->frame->ack != c->ackEspE) c->retransmit = true;
	
	  c->dataReceived = "";
	  
	  // Se verifica el payload recibido, si es el esperado se escribe
	  // en el archivo de salida, sino se descarta
	  while(j < (int)c->msgR->payloadTemporal.size())
	  {
	    // Se verifica el id de payload recibido
	    if(c->ackEspR == c->msgR->payloadTemporal[j]->idPayload)
	    { 
	      write = true;
	      c->ackEspR = (c->ackEspR + 1)%4;  // Actualizo de una vez el ack de recepción esperado
	    } else write = false;
	    
	    // Si el payload es el esperado se escribe en el archivo de salida
	    if(write) c->dataReceived.append(c->msgR->payloadTemporal[j]->data);
	    
	    j++;
	  }
	  
	  // Se escribe en el archivo de salida
	  out_filedata << c->dataReceived; 
	  c->msgRecv++;
	  write = false;
	  
	}else{
	  // Se pide retransmisión vía el bool retransmit
	  c->msgErr++;
	  c->msgRecv++;
	  c->retransmit = true; 
	}
	break;
	
      case LOST: cout << "LOST" << endl; break;
      case FIN:
	// Si ya se terminó de enviar la data, break!
	if(c->endTrans) finished = true;
	else c->iveReceivedFIN = true;
	break;
    }
    
    // Se escribe en el log
    logout << "Numero de tramas erroneas actual:\t" << c->msgErr << "\n***\n\n";
    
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