/**********************************************************/
/*/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\*/
/*
(C) 1997 TSR/Aholab - ETSII/IT Bilbao (UPV/EHU)

Nombre fuente................ tfil_io.cpp
Nombre paquete............... aHoTTS
Lenguaje fuente.............. C++
Estado....................... -
Dependencia Hard/OS.......... -
Codigo condicional........... -

Codificacion................. Borja Etxebarria
.............................

Version  dd/mm/aa  Autor     Proposito de la edicion
-------  --------  --------  -----------------------
2.0.0	 16/12/26  iñigo     Quito dependencias de xalloc.h
1.0.1	 22/06/24  Jon       Añadir Idioma externo	
1.0.0    31/01/00  borja     codefreeze aHoTTS v1.0
0.0.0    --/--/98  Borja     Codificacion inicial.

======================== Contenido ========================
<DOC>
</DOC>
===========================================================
*/
/*/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\*/
/**********************************************************/

#include <string.h>
#include <assert.h>

//#include "xalloc.h"
#include "uti.h"
#include "tfil.hpp"
 
/**********************************************************/

TxtFilt::TxtFilt( VOID )
{
	initialized=FALSE;
	lfrontier=rfrontier=NULL;
}

/**********************************************************/

TxtFilt::~TxtFilt ( )
{
	if (lfrontier) free(lfrontier);
	if (rfrontier) free(rfrontier);
}

/**********************************************************/

BOOL TxtFilt::create( Sust *su )
{
	assert(!initialized);
	if (initialized) return FALSE;
	initialized=TRUE;

	woutack = FALSE;
	flushing = 0;

	sust=su;
	buffin[0] = 0;
	buffsust = NULL;
	buffout[0] = 0;
	sustenable=TRUE;

	return TRUE;
}

/**********************************************************/
/* Interfaz de entrada.

Parametros:
- {str} (E) cadena de texto que se quiere introducir en el
modulo de preprocesado.

Retorno:
La funcion {devuelve} el numero de caracteres de la cadena {str}
que se han aceptado. Queda en manos del usuario volver a enviar
posteriormente el resto de caracteres de la cadena {str} que no
se han aceptado, pero antes de enviar estos caracteres deberemos
leer la salida del modulo para hacer sitio, que si no no entran!

Cuando se ha enviado un flush con la funcion flush()
el modulo no acepta _ningun_ caracter de entrada hasta que el
flush se haya propagado a la salida (output() {devuelve}
NULL). */

UINT TxtFilt::input( const CHAR * str )
{

	assert(initialized);
	if (woutack || flushing || !str) return 0;

	return txtinput((CHAR *) str);   /* acepta texto */
}

/**********************************************************/

BOOL TxtFilt::input( CHAR ch )
{
	assert(initialized);
	if (woutack) return FALSE;
	if (flushing) return FALSE;
	CHAR str[2] = { '\0', '\0' };
	str[0]=ch;

	return (txtinput(str)==1);
}

/**********************************************************/
/* {devuelve} el numero maximo de caracteres de entrada
que se aceptaran */

UINT TxtFilt::get_maxin( VOID )
{
	return TXTFILT_MAXIN-strlen(buffin);
}

/**********************************************************/

BOOL TxtFilt::flush( VOID )
{
	assert(initialized);
	if (woutack) return FALSE;

	flushing++;
	return TRUE;
}

/**********************************************************/
/* Interfaz de salida de texto del modulo de preprocesado.
El texto que se ha ido introduciendo con input() se
va extrayendo ya preprocesado con esta funcion.
Se implementan varios modos de funcionamiento, incluyendo una
llamada automatica a una funcion del usuario (call-back) para
solicitar datos de entrada en caso de no haber ningun dato de
salida disponible. Ademas el proceso puede ser bloqueante si
se desea (no se sale de la funcion hasta disponer de algun
valor de salida).

Parametros:
- {mode} (E)  modo de funcionamiento en caso de no haber
texto de salida disponible. Puede ser uno de estos valores:
TF_CB_NOCALL  (0)  ---> _no_ llamar al call-back. La funcion
sale inmediatamente, y {devuelve} un puntero NULL.
TF_CB_CALL1  (1) ---> llama una vez al call-back de usuario, y
despues sale. Al llamar al callback de usuario es posible que se
genere una salida de texto preprocesado, pero no es seguro. Por tanto
el valor que la funcion {devuelve} puede ser la cadena NULL.
TF_CB_BLOCKCALL  (-1) ---> llama al call-back del usuario hasta
que consiga generar una salida valida. Por tanto en este modo la
llamada a  output es bloqueante.
- {cb_n} (E)  es un parametro que se pasa al callback y que el
usuario puede usar para lo que le convenga.

Retorno:
se {devuelve} un puntero a un buffer interno donde
se almacena la cadena de salida preprocesada. El usuario debe despues
llamar a la funcion outack() para indicar cuantos caracteres
ha aceptado.
Cuando se efectua un flush en la entrada, se propaga como NULL hasta
la salida una vez extraido todo el texto preprocesado (la funcion
{devuelve} NULL para indicar el flush). El usuario tambien debe llamar
a outack() para indicar que ha aceptado el flush (da igual
la longitud aceptada, con tal de que sea distinta de 0).
Si no hay ni flush ni salida valida, tambien se {devuelve} NULL, aunque
no hace falta llamar a outack().

En el momento en que se llame a outack() la cadena {devuelta}
por output() pierde su contenido! */


const CHAR * TxtFilt::output( BOOL *flush, INT mode, VOID *cb_n )
{
	assert(initialized);
	*flush=FALSE;
	while (1) {
		/* si no hay nada en la salida, intenta procesar la entrada */
		if ((!(*(buffout))) && (!(woutack))) txtoutput();

		if (!(*(buffout))) { /*  sigue sin haber nada en la salida */
			if (flushing) {  /* si hay algun flush pendiente */
				woutack = TRUE;  /* marcamos salida enviada */
				*flush=TRUE;
				return NULL;  /* propaga el flush a la salida */
			}
		}
		else woutack=TRUE;
		//printf("buffout %s \n",buffout);
		//printf("CHAR %d \n",woutack);
		/* si hay que llamar al call-back */
		if ((mode!=TF_CB_NOCALL)&&(!(woutack))) {
			callback(cb_n);
			if (mode==TF_CB_CALL1) mode = TF_CB_NOCALL;
		}
		else break;   /* salir */
	}
	//if(buffout)printf("vufout output %s \n",buffout);
	return (*(buffout))?buffout:NULL;  /* {devuelve} la cadena de salida */
}

/**********************************************************/
/* Interfaz de salida de texto del modulo de preprocesado.
Esta funcion sirve para enviar el ACK de texto de salida aceptado,
despues de haber hecho output(). La cadena {devuelta} por
output() pierde su contenido!.

Parametros:
- {n} (E)  numero de caracteres de salida aceptados. El modulo
borrara estos {n} caracteres, y dejara el resto, para que se
lean en una llamada output() posterior. Si se envia 0, no se
acepta ningun caracter, si se envia <0, se acepta todo lo que
hubiera en el ultimo output().

Retorno: no {devuelve} nada. */

VOID TxtFilt::outack( UINT n )
{
	assert(initialized);
	if (!woutack)	return;
	if (n) woutack=FALSE;

	/* si no habia caracteres de salida, significa que era un flush */
	if ((flushing)&&(!(*(buffout)))) {
		if (n) flushing--;	/* cualquier valor != 0 --> aceptar ack_flush y decrementar */
		return;
	}
	UINT len = strlen(buffout);
	if ((n>len)||(n==TXTFILT_ACKALL)) *(buffout) = 0;  /* borra toda la cadena */
	else if (n){memmove/*strcpy*/(buffout,buffout+n,len-n+1);} /* borra parte de la cadena */ //printf("A1 %s \n %s, %x, %d , size %d\n",buffout,buffout+n,buffout[n+1],n,sizeof(buffout));printf("A2 %s, %d \n",buffout,n); 
}

/**********************************************************/
	
/**********************************************************/

BOOL TxtFilt::set( const CHAR* param, const CHAR* val )
{
	if (!strcmp(param,"SustLLimit")) {
		if (lfrontier) free(lfrontier);
		if (val) lfrontier=strdup(val); else lfrontier=NULL;
		return TRUE;
	}

	if (!strcmp(param,"SustRLimit")) {
		if (rfrontier) free(rfrontier);
		if (val) rfrontier=strdup(val); else rfrontier=NULL;
		return TRUE;
	}

	if (!strcmp(param,"Lang")) {
		strcpy(lang,val);
		return TRUE;
	}

	return FALSE;
}

/**********************************************************/

const CHAR* TxtFilt::get( const CHAR* param ) const
{
	if (!strcmp(param,"SustLLimit")) return lfrontier;
	if (!strcmp(param,"SustRLimit")) return rfrontier;
	return NULL;
}

/**********************************************************/
