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
  Message *msg;          //Instancia de Message a usar el cliente [puede crear mas si cree conveniente]
  string datafile;       //Puede pre-almacenar los datos del .data en este string
  string dataReceived;   //Datos recibidos
  string dataToSend;     //Datos a enviar
  bool endData;          //Indica si se terminó de enviar todos los datos
  bool endTrans;         //Indica si ya se desea terminar la transmisión
  bool iveReceivedFIN;   //Indica si se ha recibido un FIN del otro ente
  long idum;             //Para el rand1
  
  //Constructor
  Client()
  {
    iveReceivedFIN = endData = endTrans = false;
    initChannel();        //La llamada de este método tiene que estar en el constructor
    msg = new Message();
    srand(time(NULL));
    idum = rand()*getpid() + 1;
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
      
      msg->frame->macDestination = strtok((char*)data.c_str(),"|");
      msg->frame->macSource      = strtok(NULL,"|");
      msg->frame->type           = atoi(strtok(NULL,"|"));
      
      msg->packet->timeToLive    = atoi(strtok(NULL,"|"));
      msg->packet->id            = atoi(strtok(NULL,"|"));
      msg->packet->protocol      = atoi(strtok(NULL,"|"));
      msg->packet->ipDestination = strtok(NULL,"|");
      msg->packet->ipSource      = strtok(NULL,"|");
      
      msg->segment->portDestination = atoi(strtok(NULL,"|"));
      msg->segment->portSource      = atoi(strtok(NULL,"|"));
      
      msg->application->operations.push_back(new AppPayload(0,OPE,PRE,"2+3"));
      msg->application->operations.push_back(new AppPayload(1,OPE,IN,"2*3"));
      msg->application->operations.push_back(new AppPayload(2,OPE,POST,"2/3"));
      
      msg->payloadTemporal.push_back(new Payload(0, "A violent reaction!"));
      msg->payloadTemporal.push_back(new Payload(1, "A clash of kings!"));
      msg->payloadTemporal.push_back(new Payload(2, "A storm of swords!"));
      
      // Se verifica la carga de datos
      cout << msg << endl;
      
    }else{
      cerr << "ERROR Client::config(): Error al leer el archivo " << filename << ".\n" 
           << "Saliendo del programa..." << endl;
      exit(-1); 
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
  void makeMessage(int n, int cotai)
  {
    dataToSend = "";
    int zeros = 0;      // Si la data a enviar es menor a MAX_DATA_PAYLOAD, se rellena con ceros
    
    // Si no se ha terminado de enviar data se forma el nuevo mensaje
    if(!endData)
    {
      // Si la data que resta a enviar es menor a MAX_DATA_PAYLOAD,
      // se debe rellenar con ceros.
      if((cotai+n) > datafile.length())
      {
	zeros = n;
	n = datafile.length() - cotai;
	zeros = zeros - n;
	endData = true;
      }
      
      string temp = datafile.substr(cotai,n);
      temp.append(zeros,'\0');
      dataToSend = serializeStringAscii(temp);
      msgSent++;
    
    // Sino, se enviarán mensajes <FIN>
    }else{
      dataToSend = serializeStringAscii("<FIN>");
      endTrans = true;
    }
  }
};

/* le supah main */
int main(int argc, char **argv)
{ 
  Client *c = new Client();
  c->config("client.conf");            // Se carga la configuración
  c->getDataFile("client.data");       // Se pre-almacena la data
  
  ofstream out_filedata;
  out_filedata.open("server.out");
  
  int cotai = 0;                       // Cota de envío de data
  int typeFrame = 0;                   // Tipo de frame, se usará a partir del lab 3.2 en adelante
  
  cout << "Conectando con el Servidor!" << endl << endl;
  int connection = c->initClient(argc, argv);
  
  // Se itera hasta el final de la transmisión
  while(true)
  {
    c->makeMessage(MAX_DATA_PAYLOAD, cotai);           // Se crea el mensaje actual a enviar
    cotai += MAX_DATA_PAYLOAD;                         // Se actualiza la cota
    
    // Se envía el mensaje
    c->sendMessagePHY(connection, (char*)c->dataToSend.c_str());
    
    // Si ya se terminó de enviar y ya se recibió fin, break!
    if(c->endTrans && c->iveReceivedFIN) break;
    
    // Se recibe el mensaje
    typeFrame = c->receiveMessagePHY(connection, c->buffer);
    
    // Se verifica el tipo de frame
    switch(typeFrame)
    {
      case FRAME: break;
      case LOST:  cout << "LOST" << endl; break;
      case FIN:   cout << "FIN"  << endl; break;
    }
    
    // Unserialize de la data recibida
    c->dataReceived = unserializeStringAscii(c->buffer);
    
    // Verificación de si es <FIN>
    if(c->dataReceived.compare("<FIN>") == 0)
    {
      // Si ya se terminó de enviar, break!
      if(c->endTrans) break;
      else c->iveReceivedFIN = true;
    
    //Sino es <FIN>, se escribe la data recibida en .out
    }else{ out_filedata << c->dataReceived; c->msgRecv++; }
  }
  
  out_filedata.close();
  c->printStatistics();
  c->closeConnection(connection);
  
  cout << "Se terminó la conexión con el Servidor." << endl;
  
  return 0;
}