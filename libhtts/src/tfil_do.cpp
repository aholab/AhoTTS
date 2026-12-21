/**********************************************************/
/*/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\*/
/*
(C) 1997 TSR/Aholab - ETSII/IT Bilbao (UPV/EHU)

Nombre fuente................ tfil_do.cp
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
Modulo de procedimientos para el preprocesamiento.
Funciones generales de control interno.
</DOC>
===========================================================
*/
/*/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\*/
/**********************************************************/

#include <string.h>

#include "tdef.h"
#include "tfil.hpp"

#ifdef HTTS_LANG_EX
#include "wrapper.hpp"
#endif
/**********************************************************/

BOOL TxtFilt::sustlfrontier( CHAR ch )
{
	if (!lfrontier) return TRUE;
	return (strchr(lfrontier,ch)!=NULL);
}

/**********************************************************/
 
BOOL TxtFilt::sustrfrontier( CHAR ch )
{
	if (!rfrontier) return TRUE;
	return (strchr(rfrontier,ch)!=NULL);
}

/**********************************************************/

int encontrar_ultimo_espacio(char original[], int n) {
    int posicion = -1; 

   for (int i = 0;( i< n && original[i]!=0); i++) {

		if ( original[i] == '.'|| original[i] == '?' || original[i] == 10 ||  original[i] == ',' ||  original[i] == ';'  || original[i] == ':' || original[i] == '!' || original[i] == ')' ) {
          posicion = i+1;

		  return posicion;	
       	}

        
   	}
	if(posicion==-1){
		int i=0;
		for (i = 0; (i< n && original[i]!=0	); i++) {

			if (original[i] == ' ') {
				posicion = i+1;
			}
		}
	
	if(posicion==-1){ return 0;}
	}
    return posicion;
}

int encontrar_ultimo_espacio_1(const CHAR * original, int n) {
    int posicion = -1; 

   for (int i = 0;( i< n && original[i]!=0); i++) {

		if ( original[i] == '.'|| original[i] == '?' || original[i] == '¿' || original[i] == 10 || original[i] == ';'  || original[i] == ':' || original[i] == '!' ) {
          posicion = i;

		  return posicion;	
       	}
        
   	}
	if(posicion==-1){ //ISC copio esto para encontrar el ultimo espacio como se hace en parse input
		int i=0;
		for (i = 0; (i< n && original[i]!=0	); i++) {

			if (original[i] == ' ') {
				posicion = i+1;
			}
		}
	if(posicion==-1){

	
		return 0;  //ISC return 0;
	}
	}
    return posicion;
}



/**********************************************************/
UINT TxtFilt::txtinput( const CHAR * str )
{
	UINT leni = strlen(str);  /* Longitud de la cadena de entrada */
	UINT lenb = strlen(buffin);  /* Longitud ocupada en el buffer de entrada */
	UINT n = TXTFILT_MAXIN - lenb;  /*    Longitud libre en el buffer   */
	if (leni>n) leni = n; /* como mucho {n} caracteres */
	//fprintf(stderr,"txtinput: leni: %d, lenb:%d,n: %d\n",leni,lenb,n);
	UINT x=encontrar_ultimo_espacio_1(str, leni);
	

	strncat (buffin,str,x+1);  /* Copia la cadena en el buffer  */
	//fprintf(stderr,"txtinput: %s, %d, %d\n",buffin,strlen(buffin),x+1);

	return   x+1;/* numero de caracteres aceptados */
}

/**********************************************************/


/**********************************************************/


/**********************************************************/

UINT TxtFilt::parseinput( VOID )
{
	
	UINT n=0;
	UINT leno=strlen(buffout);
	char* entrada;
	while ((buffin[n])&&(leno<TXTFILT_MAXOUT)) {
		#ifdef HTTS_LANG_EX
		if(!strcmp(lang,"ex")){
			//fprintf(stderr,"parseinput: %s, %d, %d\n",buffin,strlen(buffin),n); //ISC
			n=encontrar_ultimo_espacio(buffin,TXTFILT_MAXIN);
			char* entrada = (char*)malloc((n+1) * sizeof(char));
			strncpy(entrada,buffin,n);
			entrada[n]=0;
			buffsust=miWrapper->normalize(entrada);
			free(entrada);			
			break;
		}else{
		#endif
			if (!sustenable) {
				if (sustlfrontier(buffin[n])) sustenable=TRUE;
				else { buffout[leno++]=buffin[n++]; continue; }
			}
			UINT codigo = SUST_SEARCH_NO;
			CHAR *sus;
			if (sust) codigo = sust->search(buffin+n, &sus, TXTFILT_MAXIN-1);
			if (codigo==SUST_SEARCH_MAYBE) {
				if (!flushing) break; else codigo=SUST_SEARCH_NO;
			}
			else if (codigo==SUST_SEARCH_YES) {
				UINT lens = sust->len(sus);
				BOOL r=lens&&sustrfrontier(sust->val(sus)[lens-1]);
				if (!r && !buffin[n+lens]) {
					if (flushing) r=TRUE; else break;
				}
				if (r||sustrfrontier(buffin[n+lens])) {
					buffsust = sust->val(sus);  /* puntero a la sustitucion */
					n+=lens;
					break;
				}
				codigo=SUST_SEARCH_NO;
			}

			if (codigo==SUST_SEARCH_NO) {
				if (!sustrfrontier(buffin[n])) sustenable=FALSE;
				buffout[leno++]=buffin[n++];
				continue;
			}
		#ifdef HTTS_LANG_EX
		}
		#endif
	}
	
	if (n) {

		UINT lenin=strlen(buffin);
		buffout[leno]='\0';
		 memmove(buffin,buffin+n,lenin-n+1) ;

	}

	return n;
}

/**********************************************************/


VOID TxtFilt::txtoutput( VOID )
{
	UINT n=0;
	while (1) {
		if (buffsust) {  // estamos en sustitucion
			UINT lens=strlen(buffsust);
			UINT len=(TXTFILT_MAXOUT-strlen(buffout));
			if (len>lens) len=lens;
			strncat(buffout,buffsust,len);  // copiamos tanto como podamos
			if (lens==len) buffsust=0;  // si se acaba la sustitucion
			else { buffsust+=len; return; }
		}	
		n =parseinput();
		if (!n) return; 

	}
}

/**********************************************************/
