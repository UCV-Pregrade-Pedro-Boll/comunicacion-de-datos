/************************************************
*       Universidad Central de Venezuela        *
*       Facultad de Ciencias                    *
*       Escuela de Computación                  *
*       Comunicación de Datos                   *
*       Laboratorio #4                          *
*                                               *
*       Protocol Stack                          *
*                                               *
*       Stack.h                                 *
*       GDCD/gdcd 2013                          *
*                                               *
*************************************************/

/* Contiene la definición de todas las capas a simularse en el modelo de comunicación [menos la capa física].
 * La capa física la simula la clase Channel.
 * WARNING No debe modificar ninguna clase o método, ni agregar ningún nuevo atributo o método.
 * WARNING Para que todas las métodos de serialize y unserialize de cada clase funcione Ud debe desarrollar
 * las funciones serialize y unserialize de todos los tipos de datos que se necesiten. El cuerpo de dichas
 * funciones se encuentran en el source "utilities.h", Ud debe desarrollar la lógica de esas funciones.
 */

#ifndef _STACK_H_
#define _STACK_H_

#include <string.h>
#include <string>
#include <vector>
#include "utilities.h"

using namespace std;

/* 
 * Clase Payload que define la estructura de la carga útil del mensaje [NO APLICACIÓN].
 * WARNING NO DEBE MODIFICAR LA ESTRUCTURA DE ESTA CLASE NI SUS MÉTODOS.
 */
class Payload
{
public:
  int_8 idPayload;    //Id del payload numerado de 0 a SIZE_WINDOW-1
  string data;        //Datos del payload. WARNING No debe exceder de MAX_DATA_PAYLOAD
  
  //Constructor 1
  Payload()
  {
    idPayload = 0;
    data = "";
  }
  
  /* Constructor 2 
   * WARNING param @dat no debe ser mayor a MAX_DATA_PAYLOAD sino inicializa data con null
   */
  Payload(int id, string dat)
  {
    idPayload = id;
    if(dat.length() <= MAX_DATA_PAYLOAD) data = dat;
    else{ cerr << "ERROR Payload::Payload(): la carga útil no puede exceder de " << MAX_DATA_PAYLOAD << endl; data = ""; }
  }
  
  //Destructor
  ~Payload(){ }
  
  /* 
   * Serializa el Payload a su representación binaria en std::string().
   * 
   * WARNING Para que este método funcione, las funciones @serializeInt_8()
   * y serializeStringAscii() deben estar desarrolladas y completamente
   * funcionales.
   */
  string serialize()
  {
    string dataBin = "";
    dataBin.append(serializeInt_8(idPayload));    //Serializa el ID
    dataBin.append(serializeStringAscii(data));   //Serializa la data
    
    //Si la data serializada no cubre el tamaño total soportado, se rellena con ceros
    if(dataBin.length() < (MAX_DATA_PAYLOAD*8 + 8))
      dataBin.append((MAX_DATA_PAYLOAD*8 + 8)-dataBin.length(), '0');
    
    return dataBin;
  }
  
  /*
   * Deserializa una cadena de caracteres que contiene lógicamente números binarios
   * a su representación a objeto Payload.
   * 
   * param @dataBin contiene la cadane de bits representado en std::string
   * 
   * WARNING Para que este método funcione, las funciones @unserializeInt_8() y
   * @unserializeStringAscii() deben estar desarrolladas y completamente
   * funcionales.
   */
  void unserialize(string dataBin)
  {
    
    if(dataBin.length() != (MAX_DATA_PAYLOAD*8 + 8))
    {
      cerr << "ERROR Payload::unserialize(): La cadena es invalida! "
           << "Debe ser de tamaño " << (MAX_DATA_PAYLOAD*8 + 8) << endl;
      return;
    }
    
    //Deserializa el ID del payload
    idPayload = unserializeInt_8(dataBin.substr(0,8));
    
    //Deserializa los datos
    data = unserializeStringAscii(dataBin.substr(8,dataBin.length()));
  }
  
  /* Sobrecarga del operador de asignación */
  Payload &operator=(const Payload &p)
  {
    if(this != &p)
    {
      idPayload = p.idPayload;
      data = p.data;
    }
    return *this;
  }
  
  /* 
   * Sobrecarga del operador << 
   * Si desea verificar que contiene un objeto Payload puede imprimir
   * sus valores con el uso de cout
   */
  friend ostream &operator<<(ostream &stream, const Payload *p)
  {
    stream << "idPayload \t= "   << p->idPayload << endl
           << "data \t\t= "      << p->data      << endl;
    return stream;
  }
};


/* 
 * Clase AppPayload que define la estructura de la carga útil del mensaje de aplicación.
 * WARNING NO DEBE MODIFICAR LA ESTRUCTURA DE ESTA CLASE NI SUS MÉTODOS.
 */
class AppPayload
{
public:
  int id;                             //ID del Payload numerado de 0 a SIZE_WINDOW-1
  typeOperation type_operation;       //Tipo de operación a realizar [OPE, RES, ERR]
  orderOperation order_operation;     //Orden de la operación [PRE, POST, IN, NONE]
  string data;                        //La carga útil que contendrá la operación a realizar,
                                      //la respuesta de una operación o un msj de error.
                                      //WARNING No debe exceder de MAX_DATA_PAYLOAD
  
  //Constructor 1
  AppPayload()
  {
    id = 0;
    type_operation = OPE;
    order_operation = PRE;
    data = "";
  }
  
  /* Constructor 2 
   * WARNING param @_dat no debe ser mayor a MAX_DATA_PAYLOAD sino inicializa data con null
   */
  AppPayload(int _id, typeOperation t_op, orderOperation o_op, string _data)
  {
    id = _id;
    type_operation = t_op;
    order_operation = o_op;
    if(_data.length() <= MAX_DATA_PAYLOAD) data = _data;
    else{ cerr << "ERROR AppPayload::AppPayload(): la carga útil no puede exceder de " << MAX_DATA_PAYLOAD << endl; data = ""; }
  }
  
  //Destructor
  ~AppPayload()
  {
    
  }
  
  /* 
   * Serializa el AppPayload a su representación binaria en std::string().
   * 
   * WARNING Para que este método funcione, las funciones @serializeInt_8()
   * y serializeStringAscii() deben estar desarrolladas y completamente
   * funcionales.
   */
  string serialize()
  {
    string dataBin = "";
    
    //Serializa el ID
    dataBin.append(serializeInt_8(id));
    
    //Serializa el tipo de operación
    switch(type_operation)
    {
      case OPE: dataBin.append("00010000"); break;
      case RES: dataBin.append("00010001"); break;
      case ERR: dataBin.append("00000001"); break;
      default:  break;
    }
    
    //Serializa el orden de la operación
    switch(order_operation)
    {
      case IN:   dataBin.append("00000001"); break;
      case PRE:  dataBin.append("00000010"); break;
      case POST: dataBin.append("00000011"); break;
      case NONE: dataBin.append("00000000"); break;
      default:  break;
    }
    
    //Serializa los datos
    dataBin.append(serializeStringAscii(data));
    
    //Si la data serializada no cubre el tamaño total soportado, se rellena con cero
    if(dataBin.length() < (MAX_DATA_PAYLOAD*8 + 24))
      dataBin.append((MAX_DATA_PAYLOAD*8 + 24)-dataBin.length(), '0');
    
    return dataBin;
  }
  
  /*
   * Deserializa una cadena de caracteres que contiene lógicamente números binarios
   * a su representación a objeto AppPayload.
   * 
   * param @dataBin contiene la cadane de bits representado en std::string
   * 
   * WARNING Para que este método funcione, las funciones @unserializeInt_8() y
   * @unserializeStringAscii() deben estar desarrolladas y completamente
   * funcionales.
   */  
  void unserialize(string dataBin)
  {
    if(dataBin.length() != (MAX_DATA_PAYLOAD*8 + 24))
    {
      cerr << "ERROR AppPayload::unserialize(): La cadena pasada es invalida! "
           << "Debe ser de tamaño " << (MAX_DATA_PAYLOAD*8 + 24) << endl;
      return;
    }
    
    id = unserializeInt_8(dataBin.substr(0,8));
    
    string temp = dataBin.substr(8,8);
    if(temp.compare("00010000") == 0)      type_operation = OPE;
    else if(temp.compare("00010001") == 0) type_operation = RES;
    else if(temp.compare("00000001") == 0) type_operation = ERR;
    
    temp = dataBin.substr(16,8);
    if(temp.compare("00000001") == 0)      order_operation = IN;
    else if(temp.compare("00000010") == 0) order_operation = PRE;
    else if(temp.compare("00000011") == 0) order_operation = POST;
    else if(temp.compare("00000000") == 0) order_operation = NONE;
    
    data = unserializeStringAscii(dataBin.substr(24, dataBin.length()));  
  }
  
  /* Sobrecarga del operador de asignación */
  AppPayload &operator=(const AppPayload &ap)
  {
    if(this != &ap)
    {
      id = ap.id;
      type_operation = ap.type_operation;
      order_operation = ap.order_operation;
      data = ap.data;
    }
    return *this;
  }
  
  /* 
   * Sobrecarga del operador << 
   * Si desea verificar que contiene un objeto AppPayload puede imprimir
   * sus valores con el uso de cout.
   */
  friend ostream &operator<<(ostream &stream, const AppPayload *ap)
  {
    stream << "ID Payload \t= "     << ap->id              << endl
           << "type_operation \t= " << ap->type_operation  << endl
           << "order_operation = "  << ap->order_operation << endl
           << "data \t\t= "         << ap->data            << endl;
    return stream;
  }
};


/* 
 * Clase Application que define todas las características necesarias para la aplicación
 * a simularse en el stack de protocolos
 * WARNING NO DEBE MODIFICAR LA ESTRUCTURA DE ESTA CLASE.
 */
class Application
{
public:
  vector<AppPayload*> operations;       //Operaciones [Payload]. WARNING No debe exceder de MAX_NUM_PAYLOAD.
  
  //Constructor 1
  Application()
  {
    operations.reserve(MAX_NUM_PAYLOAD);
  }
  
  //Destructor
  ~Application()
  {
    operations.~vector();
  }
  
  /* 
   * Serializa un objeto Application a su representación binaria en std::string().
   * 
   * WARNING Este método funciona sin dependencia de ninguna otra función que no esté
   * desarrollada aun, pero las funciones que AppPayload dependa deben estar desarrolladas.
   */
  string serialize()
  {
    string dataBin = "";
    for(unsigned int i = 0; i < operations.size(); i++)
      dataBin.append(operations[i]->serialize());
    
    return dataBin;
  }
  
  /*
   * Deserializa una cadena de caracteres que contiene lógicamente números binarios
   * a su representación a objeto Application.
   * 
   * param @dataBin contiene la cadane de bits representado en std::string
   * 
   * WARNING Este método funciona sin dependencia de ninguna otra función que no esté
   * desarrollada aun, pero las funciones que AppPayload dependa deben estar desarrolladas.
   */
  void unserialize(string dataBin)
  {
    if(!operations.empty()) operations.clear();
    
    int limit = dataBin.length();
    int limi= 0;
    string temp = "";
    AppPayload *p;
    
    while(limi < limit)
    {
      temp = dataBin.substr(limi, 264);
      p = new AppPayload();
      p->unserialize(temp);
      operations.push_back(p);
      limi += 264;
    }
  }
  
  /* Sobrecarga del operador de asignación */
  Application &operator=(Application &a)
  {
    if(this != &a)
    {
      operations = a.operations;
    }
    return *this;
  }
  
  /* Sobrecarga del operador << 
   * Si desea verificar que contiene un objeto AppPayload puede imprimir
   * sus valores con el uso de cout
   */
  friend ostream &operator<<(ostream &stream, const Application *a)
  {
    stream << "Operations: Size = " << a->operations.size() <<" \n" << a->operations << endl;
    return stream;
  }
};


/* 
 * Clase Segment que define todas las características necesarias para las funcionalidades de
 * la capa de Transporte.
 * WARNING NO DEBE MODIFICAR LA ESTRUCTURA DE ESTA CLASE.
 */
class Segment
{
public:
  int_16 portDestination;       //Puerto destino
  int_16 portSource;            //Puerto origen
  segmentType segment_type;     //Tipo de segmento
  
  //Constructor 1
  Segment()
  {
    portDestination = portSource = 0;
    segment_type = DATA;
  }
  
  //Constructor 2
  Segment(int_16 portD, int_16 portS, segmentType st)
  {
    portDestination = portD;
    portSource = portS;
    segment_type = st;
  }
  
  //Destructor
  ~Segment()
  {
    
  }
  
  /* 
   * Serializa un objeto Segment a su representación binaria en std::string().
   * 
   * WARNING Para que este método funcione la función @serializeInt_16()
   * debe estar desarrollada y completamente funcional.
   */
  string serialize()
  {
    string dataBin = "";
    
    //Serializa el puerto destino
    dataBin.append(serializeInt_16(portDestination));
    
    //Serializa el puerto origen
    dataBin.append(serializeInt_16(portSource));
    
    //Serializa el tipo de segmento
    switch(segment_type)
    {
      case INI:    dataBin.append("00000010"); break;
      case INIACK: dataBin.append("00010111"); break;
      case ACK:    dataBin.append("00010000"); break;
      case DATA:   dataBin.append("00010001"); break;
      case FINT:   dataBin.append("00110010"); break;
      default:     dataBin.append("00010001"); break;
    }
    
    return dataBin;
  }
  
  /*
   * Deserializa una cadena de caracteres que contiene lógicamente números binarios
   * a su representación a objeto Segment.
   * 
   * param @dataBin contiene la cadane de bits representado en std::string
   * 
   * WARNING Para que este método funcione la función @unserializeInt_16() debe estar
   * desarrollada y completamente funcional.
   */
  void unserialize(string dataBin)
  {
    //Deserializa el puerto destino
    portDestination = unserializeInt_16(dataBin.substr(0,16));
    
    //Deserializa el puerto origen
    portSource = unserializeInt_16(dataBin.substr(16,16));
    
    string temp = dataBin.substr(32,8);
    
    //Deserializa el tipo de segmento
    if(temp.compare("00000010") == 0)      segment_type = INI;
    else if(temp.compare("00010111") == 0) segment_type = INIACK;
    else if(temp.compare("00010000") == 0) segment_type = ACK;
    else if(temp.compare("00010001") == 0) segment_type = DATA;
    else if(temp.compare("00110010") == 0) segment_type = FINT;
  }
  
  /* Sobrecarga del operador de asignación */
  Segment &operator=(const Segment &s)
  {
    if(this != &s)
    {
      portDestination = s.portDestination;
      portSource = s.portSource;
      segment_type = s.segment_type;
    }
    return *this;
  }
  
  /* Sobrecarga del operador << 
   * Si desea verificar que contiene un objeto Segment puede imprimir
   * sus valores con el uso de cout.
   */
  friend ostream &operator<<(ostream &stream, const Segment *s)
  {
    stream << "portDestination = "   << s->portDestination << endl
	   << "portSouce \t= "       << s->portSource      << endl
	   << "segment_type \t= "    << s->segment_type    << endl;
    return stream;
  }
};


/* 
 * Clase Packet que contiene todas las características necesarias para lograr las funcionalidades
 * de la capa de Red. Solo será tomado en cuenta su representación en el mensaje, las funcionalidades
 * de direccionamiento no se simularán.
 * WARNING NO DEBE MODIFICAR LA ESTRUCTURA DE ESTA CLASE.
 */
class Packet
{
public:
  int_8 headerLength;          //Tamaño de la cabecera de red [Constante]
  int_8 totalLength;           //Tamaño total del paquete [Variable en función del Payload]
  int_8 timeToLive;            //Time to Live [Constante]
  int_8 id;                    //Identificación del paquete [Constante]
  int_8 protocol;              //Protocolo que encapsula [Constante]
  string ipDestination;        //IP destino [formato x.x.x.x donde 0 <= x <= 255]
  string ipSource;             //IP origen [formato x.x.x.x donde 0 <= x <= 255]
  
  //Constructor 1
  Packet()
  {
    headerLength = totalLength = timeToLive = id = protocol = 0;
    ipDestination = ipSource = "0.0.0.0";
  }
  
  //Constructor 2
  Packet(int_8 hl, int_8 tl, int_8 ttl, int_8 _id, int_8 prot, string ipd, string ips)
  {
    headerLength = hl;
    totalLength = tl;
    timeToLive = ttl;
    id = _id;
    protocol = prot;
    ipDestination = ipd;
    ipSource = ips;
  }
  
  //Destructor
  ~Packet(){ }
  
  /* 
   * Serializa un objeto Packet a su representación binaria en std::string().
   * 
   * WARNING Para que este método funcione la función @serializeInt_8() debe
   * estar desarrollada y completamente funcional. La función serializeIP no
   * tiene que desarrollarla, ya se encuentra desarrollada.
   */
  string serialize()
  {
    string dataBin = "";
    dataBin.append(serializeInt_8(headerLength));     //Serializa el headerLength
    dataBin.append(serializeInt_8(totalLength));      //Serializa el totalLength
    dataBin.append(serializeInt_8(timeToLive));       //Serializa el Time to Live
    dataBin.append(serializeInt_8(id));               //Serializa el id
    dataBin.append(serializeInt_8(protocol));         //Serializa el protocol
    dataBin.append(serializeIP(ipDestination));       //Serializa la IP Destino
    dataBin.append(serializeIP(ipSource));            //Serializa la IP Origen
    
    return dataBin;
  }
  
  /*
   * Deserializa una cadena de caracteres que contiene lógicamente números binarios
   * a su representación a objeto Packet.
   * 
   * param @dataBin contiene la cadane de bits representado en std::string
   * 
   * WARNING Para que este método funcione la función @unserializeInt_8() debe estar
   * desarrollada y completamente funcional. La función @unserializeIP() no debe
   * desarrollarla, ya se encuentra desarrollada.
   */
  void unserialize(string dataBin)
  {
    headerLength = unserializeInt_8(dataBin.substr(0,8));       //Deserializa el headerLength
    totalLength = unserializeInt_8(dataBin.substr(8,8));        //Deserializa el totalLength
    timeToLive = unserializeInt_8(dataBin.substr(16,8));        //Deserializa el Time To Live
    id = unserializeInt_8(dataBin.substr(24,8));                //Deserializa el id
    protocol = unserializeInt_8(dataBin.substr(32,8));          //Deserializa el protocol
    ipDestination = unserializeIP(dataBin.substr(40,32));       //Deserializa la IP Destino
    ipSource = unserializeIP(dataBin.substr(72,32));            //Deserializa la IP Origen
  }
  
  /* Sobrecarga del operador de asignación */
  Packet &operator=(const Packet &p)
  {
    if(this != &p)
    {
      headerLength = p.headerLength;
      totalLength = p.totalLength;
      timeToLive = p.timeToLive;
      id = p.id;
      protocol = p.protocol;
      ipDestination = p.ipDestination;
      ipSource = p.ipSource;
    }
    return *this;
  }
  
  /* Sobrecarga del operador << 
   * Si desea verificar que contiene un objeto Packet puede imprimir
   * sus valores con el uso de cout.
   */
  friend ostream &operator<<(ostream &stream, const Packet *p)
  {
    stream << "headerLength \t= "  << p->headerLength  << endl
	   << "totalLength \t= "   << p->totalLength   << endl
	   << "timeToLive \t= "    << p->timeToLive    << endl
	   << "id \t\t= "          << p->id            << endl
	   << "protocol \t= "      << p->protocol      << endl
	   << "ipDestination \t= " << p->ipDestination << endl
	   << "ipSource \t= "      << p->ipSource      << endl;
    return stream;
  }
};


/* 
 * Clase Frame que contiene todas las características necesarias para las funcionalidades
 * de la capa de Enlace de Datos. El direccionamiento local será tomado en cuenta como un
 * solo salto [No hay dispositivos intermedios].
 * WARNING NO DEBE MODIFICAR LA ESTRUCTURA DE ESTA CLASE.
 */
class Frame
{
public:
  int_8 type;               //Tipo de protocolo que encapsula el frame
  int_8 ack;                //Número de reconocimiento
  int_8 size;               //Tamaño del payload transportado
  string macDestination;    //MAC destino
  string macSource;         //MAC origen
  string crc;               //Código de detección de errores
  
  //Constructor 1
  Frame()
  {
    type = ack = size = 0;
    macDestination = macSource = "00:00:00:00:00:00";
    crc = "00000000";
  }
  
  //Constructor 2
  Frame(int_8 t, int_8 a, int_8 s, string macd, string macs, string _crc)
  {
    type = t;
    ack = a;
    size = s;
    macDestination = macd;
    macSource = macs;
    crc = _crc;
  }
  
  //Destructor
  ~Frame(){ }
  
  /* 
   * Serializa un objeto Frame a su representación binaria en std::string().
   * 
   * WARNING Para que este método funcione la función @serializeInt_8() debe
   * estar desarrollada y completamente funcional. La función serializeMAC no
   * tiene que desarrollarla, ya se encuentra desarrollada.
   */
  string serialize()
  {
    string dataBin = "";
    dataBin.append(serializeMAC(macDestination));     //Serializa la MAC Destino
    dataBin.append(serializeMAC(macSource));          //Serializa la MAC Origen
    dataBin.append(serializeInt_8(type));             //Serializa el type
    dataBin.append(serializeInt_8(ack));              //Serializa el ack
    dataBin.append(serializeInt_8(size));             //Serializa el size
    
    return dataBin;
  }
  
  /*
   * Deserializa una cadena de caracteres que contiene lógicamente números binarios
   * a su representación a objeto Frame.
   * 
   * param @dataBin contiene la cadane de bits representado en std::string
   * 
   * WARNING Para que este método funcione la función @unserializeInt_8() debe estar
   * desarrollada y completamente funcional. La función @unserializeMAC() no debe
   * desarrollarla, ya se encuentra desarrollada.
   */
  void unserialize(string dataBin)
  {
    macDestination = unserializeMAC(dataBin.substr(0,48));      //Deserializa la MAC Destino
    macSource = unserializeMAC(dataBin.substr(48,48));          //Deserializa la MAC Origen
    type = unserializeInt_8(dataBin.substr(96,8));              //Deserializa el type
    ack = unserializeInt_8(dataBin.substr(104,8));              //Deserializa el ack
    size = unserializeInt_8(dataBin.substr(112,8));             //Deserializa el size
  }
  
  /* Sobrecarga del operador de asignación */
  Frame &operator=(const Frame &f)
  {
    if(this != &f){
      type = f.type;
      ack = f.ack;
      size = f.size;
      macDestination = f.macDestination;
      macSource = f.macSource;
      crc = f.crc;
    }
    return *this;
  }
  
  /* Sobrecarga del operador << 
   * Si desea verificar que contiene un objeto Frame puede imprimir
   * sus valores con el uso de cout.
   */
  friend ostream &operator<<(ostream &stream, const Frame *f)
  {
    stream << "macDestination \t= " << f->macDestination << endl
	   << "macSource \t= "      << f->macSource      << endl
	   << "type \t\t= "         << f->type           << endl
	   << "ack \t\t= "          << f->ack            << endl
	   << "size \t\t= "         << f->size           << endl
	   << "crc \t\t= "          << f->crc            << endl;
    return stream;
  }
};


/* 
 * Convierte en std::string a un std::vector que contiene objetos Payload.
 * WARNING NO MODIFICAR ESTA FUNCIÓN.
 */
string toString_vectorPayload(vector<Payload*> v)
{
  if(v.empty()) return "null";
  
  string result = "";
  
  for(unsigned int i = 0; i < v.size(); i++)
  {
    result.append(toString_int_8(v[i]->idPayload));
    result.append("|");
    result.append(v[i]->data);
    if(i < (v.size() - 1)) result.append("|");
  }
  return result;
}

/* 
 * Convierte en std::string a un std::vector que contiene objetos AppPayload.
 * WARNING NO MODIFICAR ESTA FUNCIÓN.
 */
string toString_vectorAppPayload(vector<AppPayload*> v)
{
  if(v.empty()) return "null";
  
  string result = "";
  
  for(unsigned int i = 0; i < v.size(); i++)
  {
    result.append(toString_int_8(v[i]->id));
    result.append("|");
    result.append(toString_typeOperation(v[i]->type_operation));
    result.append("|");
    result.append(toString_orderOperation(v[i]->order_operation));
    result.append("|");
    result.append(v[i]->data);
    if(i < (v.size() - 1)) result.append("|");
  }
  return result;
}


#endif
