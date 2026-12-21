
/**********************************************************/
/*/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\*/
/*
(C) 1997 TSR/Aholab - ETSII/IT Bilbao (UPV/EHU)

Nombre fuente................ wrapper.hpp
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

#ifndef WRAPPER_HPP
#define WRAPPER_HPP
#include "tdef.h"
#include "string.hpp"
#include "htts_cfg.h"

#ifdef HTTS_LANG_EX


class ExtLangLing {
public:
    virtual ~ExtLangLing() = default;
    virtual char* normalization(const char* input) = 0;
    virtual char* transcription(const char* input) = 0;  
};
	

class wrapper {
private:
    ExtLangLing* langInstance;
    String hdicdbname; //cambiar el hdicdbname
    String lang_variant;
    String  lang;
public:
    // Constructor
    wrapper();

    // Destructor
    ~wrapper();

    BOOL initialize();

    // Función para normalizar
    char* normalize(const char* input);

    // Función para transcribir
    char* transcribe(const char* input);

	BOOL set( const char* param, const char* val );

	const char* get( const char* param );

};

#endif /* WRAPPER_HPP */

#endif