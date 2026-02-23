/************************************************
*       Universidad Central de Venezuela        *
*       Facultad de Ciencias                    *
*       Escuela de Computación                  *
*       Comunicación de Datos                   *
*       Laboratorio #4                          *
*                                               *
*       Protocol Stack                          *
*                                               *
*       utilities.h                             *
*       GDCD/gdcd 2013                          *
*                                               *
*************************************************/

/* Se especifican una serie de definiciones y funciones que permitirán el funcionamiento
 * de ciertas partes de la simulación del stack de protocolos para la comunicación como
 * la serialización y deserialización de datos, algunas funciones toString() y otras
 * funciones que le ayudará en el desarrollo.
 * WARNING: Aquellas funciones que estén marcadas con el label WARNING y no posean un
 * cuerpo definido deben ser desarrolladas.
 */

#ifndef _UTILITIES_H_
#define _UTILITIES_H_

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <string>
#include <fstream>
#include <vector>

//Defines para el rand1
#define IA 16807
#define IM 2147483647
#define AM (1.0/IM)
#define IQ 127773
#define IR 2836
#define NTAB 32
#define NDIV (1 + (IM - 1)/NTAB)
#define EPS 1.2e-7
#define RNMX (1.0 - EPS)
#define MASK 123459876

#define MAX_DATA_PAYLOAD 30             /* Máximo tamaño de payload */
#define MAX_NUM_PAYLOAD 3               /* Máximo número de payloads que puede transportar un mensaje */

typedef unsigned char int_8;            /* int de 8 bits  */
typedef unsigned short int_16;          /* int de 16 bits */
typedef unsigned int int_32;            /* int de 32 bits */

typedef enum {OPE,ERR,RES} typeOperation;               /* Tipo de Operación (Aplicación)     */
typedef enum {IN,PRE,POST,NONE} orderOperation;         /* Orden de la operación (Aplicación) */
typedef enum {INI,INIACK,ACK,DATA,FINT} segmentType;    /* Tipo de segmento (Transporte)      */

using namespace std;

/* Función itoa para G++ */
char* itoa(int, char*, int);

/* Función toString para int_8 */
string toString_int_8(int_8);

/* Sobrecarga del operador << para los datos de tipo int_8 */
ostream &operator<< (ostream &stream, const int_8 &i){ stream  << (int)i; return stream; }

/* Sobrecarga del operador << para los datos de tipo segmentType */
ostream &operator<< (ostream &stream, const segmentType &st)
{
  switch(st)
  {
    case INI:    stream << "INI";    break;
    case ACK:    stream << "ACK";    break;
    case INIACK: stream << "INIACK"; break;
    case DATA:   stream << "DATA";   break;
    case FINT:   stream << "FINT";   break;
  }
  return stream;
}

/* Sobrecarga del operador << para los datos de tipo typeOperation */
ostream &operator<< (ostream &stream, const typeOperation &to)
{
  switch(to)
  {
    case OPE: stream << "OPE"; break;
    case RES: stream << "RES"; break;
    case ERR: stream << "ERR"; break;
  }
  return stream;
}

/* Sobrecarga del operador << para los datos de tipo orderOperation */
ostream &operator<< (ostream &stream, const orderOperation &op)
{
  switch(op)
  {
    case IN:   stream << "IN";   break;
    case PRE:  stream << "PRE";  break;
    case POST: stream << "POST"; break;
    case NONE: stream << "NONE"; break;
  }
  return stream;
}


/* Sobrecarga del operador << para las estructuras de datos std::vector */
template<typename T>
ostream &operator<<(ostream &stream, const vector<T> v)
{
  if(v.empty()) stream << "null";
  for(unsigned int i = 0; i < v.size(); i++)
    stream << "item #" << i << " :" << endl << v[i] << endl; 
  return stream;
}


/* 
 * Serializa un int_8 a su representación binaria en un std::string.
 * WARNING ¡Debe desarrollar esta función!
 */
std::string serializeInt_8(int_8 i)
{
  char *byte;
  int zeros;
  string dataBin = "";
  
  byte = (char*) malloc(sizeof(char)*8);
  memset(byte, 0x00, 8);
  byte[8] = '\0';
  
  itoa(i, byte, 2);
  zeros = 8 - strlen(byte);
  dataBin.append(zeros,'0');
  
  dataBin.append((string)byte);
  free(byte);
  
  return dataBin;
}


/* 
 * Deserializa una cadena de bits a su representación int_8.
 * dataBin debe ser un std::string de tamaño menor o igual a 8.
 * WARNING ¡Debe desarrollar esta función!
 */
int_8 unserializeInt_8(string dataBin)
{
  if(dataBin.size() > 8) { cerr << "Error serializando int_8 a binario." << endl; return 0; }
  unsigned char valueChar = strtol(dataBin.c_str(), NULL, 2);
  return valueChar;
}


/* 
 * Serializa un int_16 a su representación binaria en un std::string.
 * WARNING ¡Debe desarrollar esta función!
 */
string serializeInt_16(int_16 i)
{
  char *byte_2;
  int zeros;
  string dataBin = "";
  
  byte_2 = (char*) malloc(sizeof(char)*16);
  memset(byte_2, 0x00, 16);
  byte_2[16] = '\0';
  
  itoa(i, byte_2, 2);
  zeros = 16 - strlen(byte_2);
  dataBin.append(zeros,'0');
  
  dataBin.append((string)byte_2);
  free(byte_2);
  
  return dataBin;
}


/* 
 * Deserializa una cadena de bits a su representación int_16.
 * dataBin debe ser un std::string de tamaño menor o igual a 16.
 * WARNING ¡Debe desarrollar esta función!
 */
int_16 unserializeInt_16(string dataBin)
{
  if(dataBin.size() > 16) { cerr << "Error serializando int_16 a binario." << endl; return 0; }
  int_16 i = strtol(dataBin.c_str(), NULL, 2);
  return i;
}


/* 
 * Serializa un int_32 a su representación binaria en un std::string.
 * WARNING ¡Debe desarrollar esta función!
 */
string serializeInt_32(int_32 i)
{
  char *byte_4;
  int zeros;
  string dataBin = "";
  
  byte_4 = (char*) malloc(sizeof(char)*32);
  memset(byte_4, 0x00, 32);
  byte_4[32] = '\0';
  
  itoa(i, byte_4, 2);
  zeros = 32- strlen(byte_4);
  dataBin.append(zeros,'0');
  
  dataBin.append((string)byte_4);
  free(byte_4);
  
  return dataBin;
}


/* 
 * Deserializa una cadena de bits a su representación int_32.
 * dataBin debe ser un std::string de tamaño menor o igual a 32.
 * WARNING ¡Debe desarrollar esta función!
 */
int_32 unserializeInt_32(string dataBin)
{
  if(dataBin.size() > 32) { cerr << "Error serializando int_32 a binario." << endl; return 0; }
  int_32 i = strtol(dataBin.c_str(), NULL, 2);
  return i;
}


/*
 * Serializa un caracter a su representación binaria en un std::string.
 * WARNING ¡Debe desarrollar esta función!
 */
string serializeChar(char c){ return serializeInt_8(c); }


/* 
 * Deserializa una cadena de bits a su representación char.
 * dataBin debe ser un std::string de tamaño menor o igual a 8.
 * WARNING ¡Debe desarrollar esta función!
 */
char unserializeChar(string dataBin)
{
  if(dataBin.size() > 8) { cerr << "Error serializando char a binario." << endl; return 0x00; }
  return unserializeInt_8(dataBin);
}


/* 
 * Serializa una cadena de caracteres que contiene caracteres ASCII [lógicamente] a su representación
 * binaria almacenada en un std::string. Cada caracter se considera de 8 bits.
 * data contiene los datos a serializar.
 * WARNING: ¡Debe desarrollar esta función!
 */
string serializeStringAscii(string data)
{
  /*int n = data.size();
  int charValue;
  int zeros;
  char* byte;
  string dataBin = "";
  
  byte = (char*) malloc(sizeof(char)*8);
  memset(byte, 0x00, 8);
  byte[8] = '\0';
  
  for(int i=0; i<n; i++)
  {
    charValue = data[i];
    itoa(charValue, byte, 2);
    zeros = 8 - strlen(byte);
    dataBin.append(zeros,'0');
    dataBin.append((string)byte);
  }
  free(byte);*/
  
  string dataBin = "";
  
  for(unsigned int i = 0; i < data.size(); i++)
  {
    dataBin.append(serializeChar(data[i]));
  }
  
  return dataBin;
}


/* 
 * Deserializa una cadena de caracteres que representa una serie de bits a su representación
 * std::string ASCII. Cada caracter se considera de 8 bits.
 * dataBin contiene la serie de números binarios que representan los caracteres ASCII.
 * WARNING ¡Debe desarrollar esta función!
 */
string unserializeStringAscii(string dataBin)
{
  string data = "";
  char c;
  
  for(unsigned int i = 0; i < dataBin.size(); i = i + 8)
  {
    if((c = unserializeChar(dataBin.substr(i,8))) != '\0')
      data.append(1,c);
  }
  
  return data;
}


/* 
 * Serializa una dirección IP almacenada en un std::string a su representación binaria
 * a ser almacenada y retornada en un std::string. El std::string retornado será de tamaño
 * 32 y la dirección IP pasada por parámetros debe tener el formato x.x.x.x donde 0 <= x <= 255.
 * Si el parámetro es invalido retornará un std:string nulo.
 * WARNING No debe modificar esta función.
 */
string serializeIP(string ip)
{
  int numPoints = 0;
  for(unsigned int i = 0; i < ip.length(); i++)
  {
    if(ip[i] == '.') numPoints++;
    if(numPoints > 3){
      cerr << "serializeIP() Error: IP invalida." << endl;
      return "";
    }
  }
  
  char *token;
  token = strtok((char*)ip.c_str(),".");
  int numOctetos = 0;
  int value;
  string dataBin = "";
  
  while(token)
  {
    numOctetos++;
    if(numOctetos > 4)
    {
      cerr << "serializeIP() Error: IP invalida." << endl;
      return "";
    }
    
    if(strlen(token) > 1 && token[0] == '0'){
      cerr << "serializeIP() Error: IP invalida." << endl;
      return "";
    }
    
    if(strlen(token) > 3)
    {
      cerr << "serializeIP() Error: IP invalida." << endl;
      return "";
    }
    
    value = atoi(token);
    
    if(value < 0 || value > 255)
    {
      cerr << "serializeIP() Error: IP invalida." << endl;
      return "";
    }
    
    dataBin.append(serializeInt_8((int_8)value));
    token = strtok(NULL,".");
  }
  return dataBin;
}


/*
 * Deserializa una cadena de caracteres que representan una serie de bits lógicamente a
 * su representación en dirección IP a ser almacenada en un std::string. La cadena dataBin
 * debe tener tamaño igual a 32 y la dirección IP retornada tiene el formato x.x.x.x donde
 * 0 <= x <= 255. Si el parámetro es invalido retornará un std:string nulo.
 * WARNING No debe modificar esta función.
 */
string unserializeIP(string dataBin)
{
  if(dataBin.length() != 32)
  {
    cerr << "unserializeIP() Error: Cadena de bits invalida. [Tamaño != 32]" << endl;
    return "";
  }
  
  string token = "";
  string ip = "";
  int_8 oct = 0;
  int_8 cont = 0;
  
  while(cont < 4)
  {
    token = dataBin.substr(cont*8,8);
    oct = (int_8) strtol(token.c_str(), NULL, 2);
    ip.append(toString_int_8(oct));
    if(cont < 3) ip.append(".");
    cont ++;
  }
  return ip;
}


/*
 * Serializa una dirección MAC almacenada en un std:string a su representación binaria
 * a ser almacenada y retornada en un std:string. El std:string retornado será de tamaño
 * igual a 48 y la dirección MAC pasada por parámetro debe tener el formato xx:xx:xx:xx:xx:xx
 * donde 0 <= x <= F. Si el parámetro pasado es erróneo, retornará un std:string nulo.
 * WARNING No debe modificar esta función.
 */
string serializeMAC(string mac)
{
  int numPoints = 0;
  for(unsigned int i = 0; i < mac.length(); i++)
  {
    if(!(mac[i] >= '0' && mac[i] <= '9') &&
       !(mac[i] >= 'a' && mac[i] <= 'f') &&
       !(mac[i] >= 'A' && mac[i] <= 'F') &&
       !(mac[i] == ':')){
      cerr << "serializeMAC() Error: MAC invalida." << endl;
      return ""; 
    }
    if(mac[i] == ':') numPoints++;
    if(numPoints > 5){
      cerr << "serializeMAC() Error: MAC invalida." << endl;
      return "";
    }
  }
  
  char *token;
  token = strtok((char*)mac.c_str(),":");
  int numOctetos = 0;
  int value;
  string dataBin = "";
  
  while(token)
  {
    numOctetos++;
    if(numOctetos > 6)
    {
      cerr << "serializeMAC() Error: MAC invalida." << endl;
      return "";
    }
    
    if(strlen(token) != 2)
    {
      cerr << "serializeMAC() Error: MAC invalida." << endl;
      return "";
    }
    
    value = strtol(token,NULL,16);
    
    if(value < 0 || value > 255)
    {
      cerr << "serializeMAC() Error: MAC invalida." << endl;
      return "";
    }
    dataBin.append(serializeInt_8((int_8)value));
    token = strtok(NULL,":");
  }
  return dataBin;
}

/*
 * Deserializa una cadena de caracteres que representan una serie de bits lógicamente a
 * su representación en dirección MAC a ser almacenada en un std::string. La cadena dataBin
 * debe tener tamaño igual a 48 y la dirección MAC retornada tiene el formato xx:xx:xx:xx:xx:xx
 * donde 0 <= x <= 255. Si el parámetro es invalido retornará un std:string nulo.
 * WARNING No debe modificar esta función.
 */
string unserializeMAC(string dataBin)
{
  if(dataBin.length() != 48)
  {
    cerr << "unserializeMAC() Error: Cadena de bits invalida. [Tamaño != 48]" << endl;
    return "";
  }
  
  string token = "";
  string mac = "";
  int_8 oct = 0;
  int_8 cont = 0;
  char temp[2];
  
  while(cont < 12)
  {
    token = dataBin.substr(cont*4,4);
    oct = (int_8) strtol(token.c_str(), NULL, 2);
    sprintf(temp, "%x", oct);
    mac.append(temp);
    cont ++;
    if(cont%2 == 0 && cont != 12 ) mac.append(":");
  }
  return mac;
}


/* Función itoa(). WARNING NO MODIFICAR ESTA FUNCIÓN */
char* itoa(int value, char* result, int base)
{
  if (base < 2 || base > 36) { *result = '\0'; return result; }
  char* ptr = result, *ptr1 = result, tmp_char;
  int tmp_value;

  do {
    tmp_value = value;
    value /= base;
    *ptr++ = "zyxwvutsrqponmlkjihgfedcba9876543210123456789abcdefghijklmnopqrstuvwxyz" [35 + (tmp_value - value * base)];
  } while ( value );
  
  if (tmp_value < 0) *ptr++ = '-';
  *ptr-- = '\0';
  while(ptr1 < ptr) {
    tmp_char = *ptr;
    *ptr--= *ptr1;
    *ptr1++ = tmp_char;
  }
  return result;
}


/* 
 * Retorna la representación de un int_8 a std::string.
 * WARNING NO MODIFICAR ESTA FUNCIÓN.
 */
string toString_int_8(int_8 i)
{
  string result = "";
  char *byte;
  
  byte = (char*) malloc(sizeof(char)*8);
  memset(byte, 0x00, 8);
  byte[8] = '\0';
  itoa(i, byte, 10);
  result.append((string)byte);
  free(byte);
  
  return result;
}


/* 
 * Retorna la representación de un int_16 a std::string.
 * WARNING NO MODIFICAR ESTA FUNCIÓN.
 */
string toString_int_16(int_16 i)
{
  string result = "";
  char *byte_2;
  
  byte_2 = (char*) malloc(sizeof(char)*16);
  memset(byte_2, 0x00, 16);
  byte_2[16] = '\0';
  itoa(i, byte_2, 10);
  result.append((string)byte_2);
  free(byte_2);
  
  return result;
}


/* 
 * Retorna la representación de un int_32 a std::string.
 * WARNING NO MODIFICAR ESTA FUNCIÓN.
 */
string toString_int_32(int_32 i)
{
  string result = "";
  char *byte_4;
  
  byte_4 = (char*) malloc(sizeof(char)*32);
  memset(byte_4, 0x00, 32);
  byte_4[32] = '\0';
  itoa(i, byte_4, 10);
  result.append((string)byte_4);
  free(byte_4);
  
  return result;
}


/* 
 * Retorna la representación de un segmentType a std::string.
 * WARNING NO MODIFICAR ESTA FUNCIÓN.
 */
string toString_segmentType(segmentType st)
{
  if(st == INI) return "INI";
  if(st == INIACK) return "INIACK";
  if(st == ACK) return "ACK";
  if(st == DATA) return "DATA";
  if(st == FINT) return "FINT";
  cerr << "toString_segmentType() Error: segmentType invalido." << endl; return "INI";
}


/* 
 * Retorna la representación de un orderOperation a std::string.
 * WARNING NO MODIFICAR ESTA FUNCIÓN.
 */
string toString_orderOperation(orderOperation op)
{
  if(op == PRE) return "PRE";
  if(op == POST) return "POST";
  if(op == IN) return "IN";
  if(op == NONE) return "NONE";
  cerr << "toString_orderOperation() Error: orderOperation invalido." << endl; return "PRE";
}


/* 
 * Retorna la representación de un typeOperation a std::string.
 * WARNING NO MODIFICAR ESTA FUNCIÓN.
 */
string toString_typeOperation(typeOperation tp)
{
  if(tp == OPE) return "OPE";
  if(tp == ERR) return "ERR";
  if(tp == RES) return "RES";
  cerr << "toString_typeOperation() Error: typeOperation invalido." << endl; return "OPE";
}

/* rand1 from Numerical Recipes */
float rand1(long *idum)
{
  int j;
  long k;
  static long iy = 0;
  static long iv[NTAB];
  float temp;
  
  if(*idum <= 0 || !iy)
  {
    if(-(*idum) < 1) *idum = 1;
    else *idum = -(*idum);
    
    for(j = NTAB + 7; j >= 0; j--)
    {
      k = (*idum)/IQ;
      *idum = IA*(*idum - k*IQ) - IR*k;
      if(*idum < 0) *idum += IM;
      if(j < NTAB) iv[j] = *idum;
    }
    iy = iv[0];
  }
  
  k = (*idum)/IQ;
  *idum = IA*(*idum - k*IQ) - IR*k;
  
  if(*idum < 0) *idum += IM;
  
  j = iy/NDIV;
  iy = iv[j];
  iv[j] = *idum;
  
  if((temp = AM*iy) > RNMX) return RNMX;
  else return temp;
}

#endif
