/**********************************************************/
/*/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\*/
/*
(C) 1997 TSR/Aholab - ETSII/IT Bilbao (UPV/EHU)

Nombre fuente................ sust.cpp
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
1.0.0    31/01/00  borja     codefreeze aHoTTS v1.0
0.0.0    --/--/98  Borja     Codificacion inicial.

======================== Contenido ========================
<DOC>
Lectura de fichero y busqueda de sustituciones.

Formato de una cadena de sustitucion:

CHAR * sust;

en {sust} realmente hay 2 cadenas, una detras de otra
separadas por un caracter '\0' que sirve como fin de
primera cadena. La segunda cadena tiene otro '\0' al
final.  La primera cadena es la que se busca, y se
debe sustituir por la segunda si se encuentra.
</DOC>
===========================================================
*/
/*/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\*/
/**********************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tdef.h"
//#include "xalloc.h"
#include "wrkbuff.h"
#include "tfil.hpp"

/**********************************************************/

Sust::Sust( VOID )
{
	nsust=0;
	sustarray=0;
}

/**********************************************************/

Sust::~Sust( VOID )
{
	close();
}

/**********************************************************/
/* valores que {devuelve} ec_sust_getsust() : */

enum {
		GETSUST_EOF,       /* hemos llegado al fin de fichero */
		GETSUST_OK,         /* es una linea con sustitucion valida */
		GETSUST_INVALID,     /* es una linea invalida */
		GETSUST_NOMEM     /* es una linea invalida */
};

/**********************************************************/
/* lee una linea del fichero de sustituciones, comprueba que vale,
y reserva memoria y la devuelve en {sust} (si sust es !=NULL). La funcion
{devuelve} un codigo en funcion del resultado.

Parametros:
- {f} (E) fichero de sustituciones
- {sust} (E/S) puntero a un puntero a char. Si {sust} es NULL, la cadena
leida se pierde (esto sirve para chequear la sintaxis de cada linea
del fichero). Si {sust} no es NULL y se lee una sustitucion valida
se reserva memoria, se salva, y se modifica {*sust} para que apunte
a esa cadena (si no hay memoria, se devuelve apuntando a NULL.

Retorno:
La funcion {devuelve} uno de estos codigos:
-GETSUST_EOF  si hemos llegado al fin de fichero.
-GETSUST_OK  es una linea con sustitucion valida. Si {sust} no
es NULL, la linea se salva.
-GETSUST_INVALID es una linea invalida.
-GETSUST_NOMEM  no hay memoria
*/

PRIVATE INT sust_getsust( FILE * f, CHAR ** sust )
{
/* Longitud necesaria en la cadena de trabajo _wrkbuff:
SUST_LEN1 --> cadena1
+2 --> comillas
SUST_LEN2 --> cadena2
+2 --> comillas
+3 --> espacio signo_igual espacio
+1 --> \n
+10 --> margen por si acaso */
#define GETSUST_MAXLEN  SUST_LEN1+2+SUST_LEN2+2+3+1+10
	CHAR *dest, *src, *suststart;
	size_t len;
	int i;
	WRKBUFF(GETSUST_MAXLEN);

	/* leemos una linea */
	if (fgets(_wrkbuff,GETSUST_MAXLEN,f)==NULL) {
		WRKBUFF_FREE();
		return GETSUST_EOF;
	}

	len = strlen(_wrkbuff);
	/* si no se ha leido toda la linea, tira lo que falta */
	if (_wrkbuff[len-1]!='\n') do { i=getc(f); } while ((i!='\n')&&(i!=EOF));
	else _wrkbuff[len-1] = 0;   /* quita el new-line final */

	src = dest = _wrkbuff;
	while (*src == ' ') src++; /* quitamos espacios */
	/* tiene que haber unas comillas */
	if (*src != '"') { WRKBUFF_FREE(); return GETSUST_INVALID; }
	else src++;

	/* copiamos hasta las comillas finales */
	while (*src) {
		if (*src != '"') *(dest++) = *(src++);
		else if (*(++src) == '"') *(dest++) = *(src++);
		else break;
	}
	*dest = '\0';   /* ya tenemos la cadena a sustituir */
	/* comprobamos que su longitud es valida */
	if ((dest-_wrkbuff)>SUST_LEN1) { WRKBUFF_FREE(); return GETSUST_INVALID; }

	/* error si la cadena es "" */
	if (!*_wrkbuff) { WRKBUFF_FREE(); return GETSUST_INVALID; }
	dest = strchr(_wrkbuff,'\0')+1;  /* actualiza posicion de final */

	/* ahora buscamos la cadena sustituta. */
	/* guardamos el punto de comienzo de la cadena sustituta */
	suststart = dest;

	while (*src == ' ') src++;  /* quitamos espacios */
	/* tiene que haber un signo igual */
	if (*src != '=') { WRKBUFF_FREE(); return GETSUST_INVALID; } else src++;
	while (*src == ' ') src++;  /* quitamos espacios */
	/* tiene que haber unas comillas */
	if (*src != '"') { WRKBUFF_FREE(); return GETSUST_INVALID; } else src++;

	/* copiamos hasta las comillas finales */
	while (*src) {
		if (*src != '"') *(dest++) = *(src++);
		else if (*(++src) == '"') *(dest++) = *(src++);
		else { src--; break; }
	}
	/* no debemos llegar al final de la cadena */
	if (! *src) { WRKBUFF_FREE(); return GETSUST_INVALID; }

	*dest = '\0';   /* ya tenemos la cadena sustituta!! */
	/* comprobamos que su longitud es valida */
	if ((dest-suststart)>SUST_LEN2) { WRKBUFF_FREE(); return GETSUST_INVALID; }

	/* salvamos la cadena */
	if (sust) {
		dest = strchr(suststart,'\0')+1;  /* actualiza posicion de final */
		len = (size_t)(dest-_wrkbuff);
		*sust = (char*)malloc(len);
		if ((*sust)==NULL) { WRKBUFF_FREE(); return GETSUST_NOMEM; }
		else memcpy(*sust,_wrkbuff,len);
  }

	WRKBUFF_FREE();
	return GETSUST_OK;  /* sustitucion valida */
}

/**********************************************************/
/* Funcion de comparacion de cadenas que necesitamos
para ordenar el array de sustituciones con qsort() */

PRIVATE int _strcmp_indirect(const void *s1, const void *s2)
{
	return strcmp(*(char**)s1,*(char**)s2);
}

/**********************************************************/
/* Carga el fichero de sustituciones (donde se en cuentran
las abreviaturas y acronimos a procesar).
Las lineas invalidas o demasiado largas se ignoran.

Parametros:
- {fname} (E)  nombre del fichero que contiene la lista de sustituciones.
- {maxmem} (E)  impone limite de memoria en bytes (0 para ninguno)

Retorno: {devuelve} TRUE si todo va bien */

BOOL Sust::open( const CHAR *fname )
{
/* Longitud necesaria en la cadena de trabajo _wrkbuff:
SUST_LEN1 --> cadena1
+1 --> \0
SUST_LEN2 --> cadena2
+1 --> \0
+10 --> margen por si acaso */
#define SUST_MAXLEN  SUST_LEN1+1+SUST_LEN2+1+10

	FILE *f;
	UINT xnsust;
	INT code;

	if ((f=fopen(fname,"r"))==NULL) return FALSE;

	/* contamos las sustituciones */
	xnsust=0;
	do {
		code=sust_getsust(f,NULL);
		if (code==GETSUST_OK) xnsust++;
	}	while (code != GETSUST_EOF);

	if (!xnsust) { WRKBUFF_FREE(); nsust=0; fclose(f); return TRUE; }

	/* reservamos memoria para el array de sustituciones */
	sustarray=(CHAR **)malloc((xnsust) * sizeof(*sustarray));
	if (!sustarray) { WRKBUFF_FREE(); fclose(f); return FALSE; } /* si no habia memoria */

	fseek(f,0,SEEK_SET); 	/* volvemos al principio del fichero */
	/* leemos todas las sustituciones */
	while (nsust<xnsust) {
		code=sust_getsust(f,sustarray+nsust);
		if (code==GETSUST_OK) { if (sustarray[nsust]!=NULL) nsust++; }
		else if (code==GETSUST_EOF) break;
	}
	fclose(f);

	/* ordenamos el array de sustituciones */
	qsort(sustarray,nsust,sizeof(CHAR *),_strcmp_indirect);
	return TRUE;
}

/**********************************************************/
/* libera la memoria reservada para las sustituciones. */

VOID Sust::close( VOID )
{
	if (!sustarray) { nsust = 0; return; }
	for (UINT i=0; i<nsust; i++) if (sustarray[i]) free(sustarray[i]);
	free(sustarray);
	sustarray=0;
	nsust=0;
}

/**********************************************************/
/* funcion de comparacion para la busqueda binaria en el array
de sustituciones. */

PRIVATE CHAR *_lastmatch;  /* ultimo posible-acierto en busqueda binaria */
PRIVATE size_t _lastmatchlen;  /* longitud de _lastmatch */
PRIVATE size_t _keylen;  /* longitud de la cadena en la que buscamos la sustitucion */

int _sust_mycmp(const void *key, const void *sust)
{
	size_t len, sustlen;
	int i;

	sustlen = strlen(*(char**)sust);
	len = (sustlen>_keylen) ? _keylen : sustlen;
	i = strncmp((char *)key,*(char**)sust,len);
	if (i==0) {  /* son iguales, pero hay que seguir */
		_lastmatch = *(char**)sust;
		_lastmatchlen = sustlen;
		return +1;
	}
	else return i;
}

/**********************************************************/
/* funcion que busca una posible sustitucion en la cadena {s}.

Parametros:
- {s} Cadena en la que buscamos hacer una posible sustitucion. No se
busca cualquier subcadena de {s}, sino que la posible sustitucion
se busca en el principio de {s}.
- {sust} Puntero en el que se devuelve un puntero a la sustitucion
encontrada (si es que se encuentra alguna.
- {maxlen} es la longitud maxima que puede llegar a tener {s}. Esto
se usa cuando tenemos una posible sustitucion pero aun no es segura
porque falta por ver algun caracter aun no disponible. Si hacen
falta mas de {maxlen} caracteres, se considera que la sustitucion
no puede completarse.

Retorno:
La funcion {devuelve} un codigo que indica el resultado de la operacion:
-SUST_SEARCH_NO  no hay sustitucion valida.
-SUST_SEARCH_YES  si hay sustitucion, y se devuelve en {sust}.
-SUST_SEARCH_MAYBE  tal vez haya, aun es pronto para decidir. Sucede
si {s} encaja con una sustitucion pero se queda corta. Cuando tengamos
mas caracteres sabremos si encaja completamente o no en una sustitucion,
por lo que habra que esperar a tener mas caracteres. */

UINT Sust::search( CHAR *s, CHAR **sust, UINT maxlen )
{
	if (!nsust) return SUST_SEARCH_NO; 	/* no hay sustitucion */
	if (!maxlen) return SUST_SEARCH_MAYBE;

	/* inicializamos la busqueda */
	_lastmatch = NULL;
	_keylen = strlen(s);
	/* busqueda binaria si {s} tiene algun caracter */
	if (_keylen) bsearch(s,sustarray,nsust,sizeof(CHAR *),_sust_mycmp);

	if (_lastmatch!=NULL) {
		/* si la posible sustitucion encaja pero es mas larga que
		la cadena disponible, nos quedamos indecisos hasta tener mas letras */
		if (_lastmatchlen>_keylen) {
			if (maxlen>_keylen) return SUST_SEARCH_MAYBE; /* siempre y cuando podamos tener mas letras */
			else return SUST_SEARCH_NO;  /* si no, no hay sustitucion */
		}

		/* encontrada! */
		*sust = _lastmatch;
		return SUST_SEARCH_YES;
	}

	return SUST_SEARCH_NO; 	/* no hay sustitucion */
}

/**********************************************************/
