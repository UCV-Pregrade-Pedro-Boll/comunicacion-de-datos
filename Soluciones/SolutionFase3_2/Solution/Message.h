/************************************************
*       Universidad Central de Venezuela        *
*       Facultad de Ciencias                    *
*       Escuela de Computación                  *
*       Comunicación de Datos                   *
*       Laboratorio #3                          *
*                                               *
*       Protocol Stack                          *
*                                               *
*       Message.h                               *
*       GDCD/gdcd 2012                          *
*                                               *
*************************************************/

/* Contiene la definición de la clase Message que permitirá simular el mensaje
 * a transmitirse por el medio físico.
 * 
 * WARNING Solo debe modificar los métodos que se requieran!
 */

#ifndef _MESSAGE_H_
#define _MESSAGE_H_

#include "Stack.h"


/*
 * Definición de la clase Message que contiene todas las características y funcionalidades
 * necesarias para cumplir su función como mensaje a transmitir por el medio.
 */
class Message
{
public:
  Frame *frame;                       //Cabecera de enlace de datos del mensaje
  Packet *packet;                     //Cabecera de red del mensaje
  Segment *segment;                   //Cabecera de transporte del mensaje
  Application *application;           //Cabecera de aplicación del mensaje
  vector<Payload*> payloadTemporal;   //Payload Temporal a usarse
  
  //Constructor 1
  Message()
  {
    frame = new Frame();
    packet = new Packet();
    segment = new Segment();
    application = new Application();
    payloadTemporal.reserve(MAX_NUM_PAYLOAD);
    
  }
  
  //Constructor 2
  Message(Frame *f, Packet *p, Segment *s, Application *a, vector<Payload*> pay)
  {
    frame = f;
    packet = p;
    segment = s;
    application = a;
    payloadTemporal = pay;
  }
  
  //Destructor
  ~Message()
  {
    delete(frame);
    delete(packet);
    delete(segment);
    delete (application);
    payloadTemporal.~vector();
  }
  
  /*
   * Calcula el CRC para el mensaje en binario. El resultado del crc debe
   * ser almacenado en el atributo crc de la cabecera frame de Message.
   * 
   * param @poli el polinomio generador
   * param @dataBin contiene la cadena de bits representada en un std::string
   * 
   * WARNING DEBE DESARROLLAR ESTA FUNCIÓN :)
   */
  void calculateCRC(string poli, string dataBin)
  {
    dataBin.append("00000000");         // Se concatenan los ceros
    int tam = dataBin.length();
    size_t pos;                         // Para obtener la posición del primer 1 en la cadena
    int j;
    
    // Itera hasta que no se puede dividir mas
    while(true)
    {
      pos = dataBin.find('1',0);   // Se determina la posición del primer 1 en la cadena
      if(pos > (tam - 9)) break;   // Si ya no se puede dividir mas, break!
      j = 0;
      
      // Se divide cada 9 bits
      for(int i = pos; i < (pos + 9); i++)
      {
	if(dataBin[i] == poli[j]) dataBin[i] = '0';
	else dataBin[i] = '1';
	j++;
      }
    }
    
    // Se asigna el CRC calculado
    frame->crc = dataBin.substr(dataBin.length()-8,8);
  }
  
  /*
   * Determina la integridad del mensaje recibido en binario. 
   * 
   * param @poli el polinomio generador
   * param @dataBin contiene la cadena de bits representada en un std::string
   * 
   * WARNING DEBE DESARROLLAR ESTA FUNCIÓN :)
   */
  bool verifyCRC(string poli, string dataBin)
  {
    int tam = dataBin.length();
    size_t pos;                         // Para obtener la posición del primer 1 en la cadena
    int j;
    
    // Itera hasta que no se puede dividir mas
    while(true)
    {
      pos = dataBin.find('1',0);   // Se determina la posición del primer 1 en la cadena
      if(pos > (tam - 9)) break;   // Si ya no se puede dividir mas, break!
      j = 0;
      
      // Se divide cada 9 bits
      for(int i = pos; i < (pos + 9); i++)
      {
	if(dataBin[i] == poli[j]) dataBin[i] = '0';
	else dataBin[i] = '1';
	j++;
      }
    }
    pos = dataBin.find('1',0);     // Se verifica si hay 1's aun en la cadena
    return (pos == string::npos);
  }
  
  /*
   * Serializa el objeto (this) Message a una cadena de caracteres binario (lógicamente)
   * para poder transmitirlo por el medio de transmisión.
   * 
   * param @level indica hasta que nivel se desea serializar. WARNING 1 <= level <= 4
   * 
   * WARNING todas las dependencias que tengan las funciones serialize de cada cabecera
   * deben ser resueltas para el correcto funcionamiento de este método.
   */
  string serialize(int level)
  {
    if(level < 1 || level > 4){ cerr << "Message::serialize() Error: level invalido." << endl; return ""; }
    
    string dataBin = "";
    if(level >= 1) dataBin.append(frame->serialize());          //Se serializa la cabecera de enlace
    if(level >= 2) dataBin.append(packet->serialize());         //Se serializa la cabecera de red
    if(level >= 3) dataBin.append(segment->serialize());        //Se serializa la cabecera de transporte
    if(level == 4) dataBin.append(application->serialize());    //Se serializa la cabecera de aplicación
    
    //Se serializa el Payload temporal si aun no se usa la capa de aplicación
    if(level < 4)
    {
      for(unsigned int i = 0; i < payloadTemporal.size(); i++)
        dataBin.append(payloadTemporal[i]->serialize());
    }
    
    //Calcula el crc para el mensaje
    calculateCRC("101101001", dataBin);
    
    //Se concatena el crc
    dataBin.append(frame->crc);
    
    return dataBin;
  }
  
  /*
   * Deserializa una cadena de caracteres que contiene la representación binaria de un Message
   * a un obejto tipo Message (this) para asi obtener sus campos.
   * 
   * param @dataBin contiene la cadena de bits representada en un std::string
   * param @level indica hasta que nivel se desea serializar. WARNING 1 <= level <= 4
   * 
   * WARNING todas las dependencias que tengan las funciones unserialize de cada cabecera
   * deben ser resueltas para el correcto funcionamiento de este método.
   */
  void unserialize(string dataBin, int level)
  {
    if(level < 1 || level > 4){ cerr << "Message::unserialize() Error: level invalido." << endl; return; }
    
    int limi = 0;
    
    //Se deserializa la cabecera de enlace
    if(level >= 1){ frame->unserialize(dataBin.substr(0,120)); limi = 120; }
    
    //Se deserializa la cabecera de red
    if(level >= 2){ packet->unserialize(dataBin.substr(120,104)); limi = 224; }
    
    //Se deserializa la cabecera de transporte
    if(level >= 3){ segment->unserialize(dataBin.substr(224,40)); limi = 264; }
    
    //Se deserializa la cabecera de aplicación
    if(level == 4){ application->unserialize(dataBin.substr(264,dataBin.length()-272)); limi = dataBin.length() - 8; }
    
    //Se deserializa el payload temporal si aun no se usa la cabecera de aplicación
    if(level < 4)
    {
      int limit = dataBin.length() - 8;
      Payload *p;
      string temp;
      
      if(!payloadTemporal.empty()) payloadTemporal.clear();
      
      while(limi < limit)
      {
	temp = dataBin.substr(limi, 248);
	p = new Payload();
	p->unserialize(temp);
	payloadTemporal.push_back(p);
	limi += 248;
      }
    }
    
    //Se deserializa el crc
    frame->crc = dataBin.substr(limi,8);
  }
  
  /*
   * Sobrecarga del operador de asignación
   */
  Message &operator=(const Message &m)
  {
    if(this != &m)
    {
      frame = m.frame;
      packet = m.packet;
      segment = m.segment;
      application = m.application;
      payloadTemporal = m.payloadTemporal;
    }
    return *this;
  }
  
  /*
   * Sobrecarga del operador <<
   * Si desea verificar los valores que posee cada atributo de Message
   * puede usar cout y así imprimirlos por consola.
   */
  friend ostream &operator<<(ostream &stream, const Message *m)
  {
    stream << "Frame :"       << endl << m->frame                  << endl
           << "Packet: "      << endl << m->packet                 << endl
           << "Segment: "     << endl << m->segment                << endl
           << "Application: " << endl << m->application            << endl
           << "PayloadTemp: Size = "  << m->payloadTemporal.size() << endl
           << m->payloadTemporal << endl;
    return stream;
  }
  
  /* Serializa el objeto Message a string para ser escrito en el archivo de salida log.out.
   * WARNING Los objetos frame, packet, segment y application deben estar inicializados.
   * WARNING 0 < level < 5
   * WARNING ¡NO MODIFICAR ESTA FUNCION!
   */
  string toString(int_8 level)
  {
    if(level < 1 || level > 4){ cerr << "Message::toString() Error: level invalido." << endl; return ""; }
    
    string msg = "||";
    
    if(frame && level >= 1){
      msg.append(frame->macDestination); msg.append("||");
      msg.append(frame->macSource); msg.append("||");
      msg.append(toString_int_8(frame->type)); msg.append("||");
      msg.append(toString_int_8(frame->ack)); msg.append("||");
      msg.append(toString_int_8(frame->size)); msg.append("||");
    }else if(!frame){ cerr << "Message::toString() Error: frame NULL." << endl; return ""; }
    
    if(packet && level >= 2)
    {
      msg.append(toString_int_8(packet->headerLength)); msg.append("||");
      msg.append(toString_int_8(packet->totalLength)); msg.append("||");
      msg.append(toString_int_8(packet->timeToLive)); msg.append("||");
      msg.append(toString_int_8(packet->id)); msg.append("||");
      msg.append(toString_int_8(packet->protocol)); msg.append("||");
      msg.append(packet->ipDestination); msg.append("||");
      msg.append(packet->ipSource); msg.append("||");
    }else if(!packet){ cerr << "Message::toString() Error: packet NULL." << endl; return ""; }
    
    if(segment && level >= 3)
    {
      msg.append(toString_int_16(segment->portDestination)); msg.append("||");
      msg.append(toString_int_16(segment->portSource)); msg.append("||");
      msg.append(toString_segmentType(segment->segment_type)); msg.append("||");
    }else if(!segment){ cerr << "Message::toString() Error: segment NULL." << endl; return ""; }
    
    if(application && level == 4)
    {
      msg.append(toString_vectorAppPayload(application->operations)); msg.append("||");
    }else if(!application){ cerr << "Message::toString() Error: application NULL." << endl; return ""; }
    
    if(level < 4)
    {
      msg.append(toString_vectorPayload(payloadTemporal)); msg.append("||");
    }
    
    msg.append(frame->crc);
    msg.append("||");
    
    return msg;
  }
};


#endif