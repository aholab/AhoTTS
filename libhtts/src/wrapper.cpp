
/**********************************************************/
/*/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\*/
/*
(C) 1997 TSR/Aholab - ETSII/IT Bilbao (UPV/EHU)

Nombre fuente................ wrapper.cpp
Nombre paquete............... aHoTTS
Lenguaje fuente.............. C++
Estado....................... -
Dependencia Hard/OS.......... -
Codigo condicional........... -

Codificacion................. 
.............................

Version  dd/mm/aa  Autor     Proposito de la edicion
-------  --------  --------  -----------------------
0.0.0    08/02/24  jon     Codificacion inicial.

======================== Contenido ========================
<DOC>
</DOC>
===========================================================
*/
/*/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\*/
/**********************************************************/


#include "wrapper.hpp"

#ifdef HTTS_LANG_EX


#ifdef HTTS_LANG_GL
#include "extlangling_gl.hpp"
#endif
#ifdef HTTS_LANG_CA
#include "extlangling_ca.hpp"
#endif
#include "httsmsg.h"
#define MAX_RESULT_LENGTH 1024



wrapper::wrapper() {
    // Constructor

}

wrapper::~wrapper() {
    delete langInstance;
    // Destructor
}

BOOL wrapper::initialize() {

    BOOL initialized = FALSE;
#if defined(HTTS_LANG_GL) 
    if (!strcmp(lang, "gl")) { //METER NUEVO IDIOMA COMO ELSE IF
   
//  	printf("Hdic:%s\n",(const char*)hdicdbname);  
        langInstance = new ExtLangLing_gl(hdicdbname,lang_variant);
        initialized = TRUE;
    }
    #endif
    #if defined(HTTS_LANG_CA)
    if (!strcmp(lang,"ca")) {
  //	printf("Hdic:%s\n",(const char*)hdicdbname);  

        langInstance = new ExtLangLing_ca(hdicdbname,lang_variant);
        initialized = TRUE;

    }
    #endif
    if (!initialized) 
        htts_error("Error with external Language initialization");





    
    return (langInstance != nullptr) ? TRUE : FALSE; ;
}

char* wrapper::normalize(const char* input) {
   
        //printf("\nVOY a normalizar %s\n",input);
        char* norm=langInstance->normalization(input);      
	//char* norm=langInstance->transcription(input);      
        if(!norm){ htts_error("Error with normalization");
        }else{
      // printf("\nTexto inicial: %s| \nTexto normaliado %s|\n",input,norm);
            return norm;
        }   

}

char* wrapper::transcribe(const char* input) {

    char* trans=langInstance->transcription(input);
    
    if(!trans){ htts_error("Error with transcription");
    }else{
      // printf("\ntransc %s, %s\n",trans,input);
        return trans; 
    }   
}

BOOL wrapper::set( const char* param, const char* val )
/*</DOC>*/
{
	if (!strcmp(param,"Lang")){ lang=val;}
    if (!strcmp(param,"lang_variant")){ lang_variant=val;}
    if (!strcmp(param,"hdicdbname")){ hdicdbname=val;} 
	return true;

}


const char* wrapper::get( const char* param )
/*</DOC>*/
{
	if (!strcmp(param,"Lang")) return lang;
}


#endif
