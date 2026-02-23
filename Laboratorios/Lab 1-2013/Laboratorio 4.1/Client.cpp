/************************************************
*       Universidad Central de Venezuela        *
*       Facultad de Ciencias                    *
*       Escuela de Computación                  *
*       Comunicación de Datos                   *
*       Laboratorio #4                          *
*                                               *
*       Protocol Stack                          *
*                                               *
*       Client.cpp                              *
*       GDCD/gdcd 2013                          *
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
  Message *msg_enviar;
  string datafile;       //Puede pre-almacenar los datos del .data en este string
  string dataReceived;   //Datos recibidos
  string dataToSend;     //Datos a enviar
  bool endData;          //Indica si se terminó de enviar todos los datos
  bool endTrans;         //Indica si ya se desea terminar la transmisión
  bool iveReceivedFIN;   //Indica si se ha recibido un FIN del otro ente
  long idum;             //Para el rand1

  vector<payload>backup;
  bool retransmitir;
  int id_pay,ack_emision,ack_recepcion,type_backup;
  
  //Constructor
  Client()
  {
    iveReceivedFIN = endData = endTrans = retransmitir =false;
    initChannel();        //La llamada de este método tiene que estar en el constructor
    msg = new Message();
    msg_enviar new Message();
    msg_recibido new Message();
    id_pay= ack_emision=ack_recepcion=type_backup=0;
    srand(time(NULL));
    idum = rand()*getpid() + 1;
  }
  
  /*
   * Configura el cliente con los parametros especificados en client.ini
   */
  void config(string filename)
  {
    ifstream infile(filename.c_str(), ifstream::in);
    string data;
    
    if(infile.good())
    {
      infile >> data;
      
      msg_enviar->frame->macDestination = strtok((char*)data.c_str(),"|");
      msg_enviar->frame->macSource      = strtok(NULL,"|");
      msg_enviar->frame->type           = atoi(strtok(NULL,"|"));
      //msg->frame->macDestine		= strtok(NULL,"|");
      //msg->frame->ack				=
		//msg->frame->size
		//msg->frame->payload   
      
      
      msg_enviar->packet->timeToLive    = atoi(strtok(NULL,"|"));
      msg_enviar->packet->id            = atoi(strtok(NULL,"|"));
      msg_enviar->packet->protocol      = atoi(strtok(NULL,"|"));
      msg_enviar->packet->ipDestination = strtok(NULL,"|");
      msg_enviar->packet->ipSource      = strtok(NULL,"|");
      
      msg_enviar->segment->portDestination = atoi(strtok(NULL,"|"));
      msg_enviar->segment->portSource      = atoi(strtok(NULL,"|"));
      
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
  
  
  /*Funcion parta generar numero pseudo aleatorio para determinar el tamaño del payload1*/
  int getNPayload(int tam_payload)
  {
		 if(tam_payload==0){return 0;}
		 if(tam_payload==1){return 1;}
 		 return(rand1(&idum)*tam_payload+1);
  }
  
  
  /*
   * Crea el nuevo mensaje a enviar según los datos de entrada.
   */
  void makeMessage(int n, int cotai)
  {
    dataToSend = "";
    int zeros = 0;      // Si la data a enviar es menor a MAX_DATA_PAYLOAD, se rellena con ceros
    int temp,menos,limite=0,indice=0,tam=0;
    string token = "";
    if(!msg_enviar->payloadTemporal.empty()){msg_enviar->payloadTemporal.clear()}
    
    if(retransmitir){menos=backup.size();}
    // Si no se ha terminado de enviar data se forma el nuevo mensaje
    if(!endData || retransmitir)
    {
      // Si la data que resta a enviar es menor a MAX_DATA_PAYLOAD,
      // se debe rellenar con ceros.
      tam=getNPayload(3-menos);
      limite=tam*n
      if(retransmitir) msg_enviar->payloadTemporal=backup;
      while(indice < tam && !endData)
      {
      	if((cotai+n)>datafile.length())
      	{
      		n = datafile.length() - cotai;
	  			endData = true;
      	}
      token=datafile.substr(cotai,n);
      msg_enviar->payloadTemporal.push_back(new Payload(idPayload,token));
      id_pay=(id_pay+1)%4;
      cotai+=n;
      indice++;
      }
     	backup=msg_enviar->payloadTemporal;
     	if(msg_enviar->payloadTemporal.empty()){ack_emisor=id_pay;}
      /*temp = datafile.length();
      if((cotai+n) > temp )
      {
			zeros = n;
			n = datafile.length() - cotai;
			zeros = zeros - n;
			endData = true;
      }
      
      string temp = datafile.substr(cotai,n);
      temp.append(zeros,'\0');*/
      dataToSend = serializeStringAscii(temp);
      msgSent++;
    
    // Sino, se enviarán mensajes <FIN>
    }else{
      dataToSend = serializeStringAscii("<FIN>");
      endTrans = true;
    }
  }
};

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
