#ifndef __TFIL_HPP__
#define __TFIL_HPP__

/**********************************************************/
/*/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\*/
/*
(C) 1997 TSR/Aholab - ETSII/IT Bilbao (UPV/EHU)

Nombre fuente................ tfil.hpp
Nombre paquete............... aHoTTS
Lenguaje fuente.............. C++
Estado....................... -
Dependencia Hard/OS.......... -
Codigo condicional........... -

Codificacion................. Borja Etxebarria
.............................

Version  dd/mm/aa  Autor     Proposito de la edicion
-------  --------  --------  -----------------------
1.0.1	 22/06/24  Jon       Añadir Idioma externo	
1.0.0    31/01/00  borja     codefreeze aHoTTS v1.0
0.0.0    --/--/98  Borja     Codificacion inicial.

======================== Contenido ========================
<DOC>
filtrado de sustituciones
</DOC>
===========================================================
*/
/*/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\*/
/**********************************************************/

#include <string.h>

#include "tdef.h"
#include "htts_cfg.h"

#ifdef HTTS_LANG_EX
#include "wrapper.hpp"
#endif
/**********************************************************/
/* cadena mas larga que se puede sustituir (acronimo mas largo) */
#define SUST_LEN1  20
/* sustitucion mas larga que puede haber (expansion de acronimo mas larga) */
#define SUST_LEN2  80

/* puede ser muy pequenyo (1), pero debe ser capaz de almacenar
cualquier cadena sustituible, asi que mejor si es mayor que
SUST_LEN1 !!! */
#define TXTFILT_MAXIN 2000  //ISC paso de 200 a 2000 para evitar la casuística de que no encuentre ruptura de frase en la primera atacada mientras el normalizadro se coma los espacios finales.

#define TXTFILT_STRMAXIN (TXTFILT_MAXIN/2)

/* longitud del buffer de salida */
#define TXTFILT_MAXOUT (TXTFILT_MAXIN+2)

/* codigo para ACK de toda la cadena en preproc_outack() */
#define TXTFILT_ACKALL ((UINT)-1)

/**********************************************************/

enum {
		SUST_SEARCH_NO,    /* no hay sustitucion */
		SUST_SEARCH_YES,   /* si hay sustitucion */
		SUST_SEARCH_MAYBE  /* tal vez haya, aun es pronto para decidir */
};


enum { TF_CB_NOCALL=0, TF_CB_CALL1=1, TF_CB_BLOCKCALL=-1 };

/**********************************************************/

class Sust {
private:
	CHAR **sustarray;  /*puntero al array de sustituciones */
	UINT nsust;   /* numero de sustituciones */
	
public:
	Sust( VOID );
	virtual ~Sust( VOID );

	BOOL open( const CHAR *fname );
	VOID close( VOID );

	UINT search( CHAR *s, CHAR **sust, UINT maxlen );

	static CHAR *key(CHAR* sust) { return sust; }
	static CHAR *val(CHAR* sust) { return sust+strlen(sust)+1; }
	static UINT len(CHAR* sust) { return strlen(sust); }
};

/**********************************************************/


class TxtFilt {
private:
	BOOL initialized;
	Sust * sust;
	CHAR *lfrontier, *rfrontier;

	UINT flushing;
	BOOL woutack;
	CHAR buffin[TXTFILT_MAXIN+1];        /* +1 para el '\0' */
	CHAR buffout[TXTFILT_MAXOUT+1];      /* +1 para el '\0' */
	CHAR buffsust_ex[TXTFILT_MAXIN+TXTFILT_MAXIN];
	CHAR *buffsust;
	CHAR lang[2];
	BOOL sustenable;

	VOID txtoutput( VOID );
	UINT txtinput( const CHAR *str );
	UINT parseinput( VOID );
	BOOL sustlfrontier( CHAR ch );
	BOOL sustrfrontier( CHAR ch );
	UINT parseinput_ex( VOID );

public:
	#ifdef HTTS_LANG_EX
	wrapper *miWrapper;	
	#endif
	TxtFilt( VOID );
	virtual ~TxtFilt();
	BOOL create( Sust *su=0 );

	UINT input( const CHAR * str );
	BOOL input( CHAR ch );
	UINT get_maxin( VOID );
	BOOL flush( VOID );
	const CHAR * output( BOOL *flush, INT mode=0, VOID *cb_n=0 );
	VOID outack( UINT n=TXTFILT_ACKALL );
	virtual VOID callback( VOID * /*cb_n  */ ) {} ;
	BOOL set( const CHAR* param, const CHAR* val );
	const CHAR* get( const CHAR* param ) const;
};

/**********************************************************/

#endif
