
/**********************************************************/
/*/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\*/
/*
(C) 1997 TSR/Aholab - ETSII/IT Bilbao (UPV/EHU)

Nombre fuente................ ex_pause.cpp
Nombre paquete............... aHoTTS
Lenguaje fuente.............. C++
Estado....................... -
Dependencia Hard/OS.......... -
Codigo condicional........... -

Codificacion................. 
.............................

Version  dd/mm/aa  Autor     Proposito de la edicion
-------  --------  --------  -----------------------
1.0.0	16/12/26   Iñigo     Quito dependencias de xalloc.h
0.0.0    08/02/24  jon     Codificacion inicial.

======================== Contenido ========================
<DOC>
Metodos de {{LangeX_Pauses}} para gestionar los modelos de
colocacion de las pausas.

Si PauNSilab se pone a 0, no se meten pausas automaticas.
</DOC>
===========================================================
*/
/*/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\*/
/**********************************************************/

#include <assert.h>
//#include "xalloc.h"
#include "httsmsg.h"
#include "ex_lingp.hpp"
#include "xx_uti.hpp"
#include "uti.h"


#ifdef HTTS_LANG_EX

/**********************************************************/

LangEX_Pauses::LangEX_Pauses( VOID )
{
	created=FALSE;

	pau_nsilab=0;
	durmean=1;
	pbreath=0;

/* seleccion de modelos por defecto. El ultimo de cada tipo
es el que se selecciona. */
	pau_model="Pau1";

}

/**********************************************************/
LangEX_Pauses::~LangEX_Pauses( VOID )
{
#ifdef HTTS_EX_PAU2
//	if (pau2_dummy_ptr) { xfree(pau2_dummy_ptr); pau2_dummy_ptr=NULL; }
#endif
}

/**********************************************************/

BOOL LangEX_Pauses::create( VOID )
{
	created=TRUE;
	return TRUE;
}

/**********************************************************/

VOID LangEX_Pauses::utt_pauses(UttWS & ut)
{
	assert(created);

	uttDefaultSentence(ut);  // aseguramos que hay alguna sentence inicial


	if (!strcmp(pau_model,"Pau1")) utt_pau1(ut); else
	htts_error("Invalid LangEX_Pauses::pau_model (%s)",(const CHAR*)pau_model);
}

/**********************************************************/

BOOL LangEX_Pauses::set( const CHAR *param, const CHAR * value )
{
	double d;
	int code = str2d(value,&d);

	if (!strcmp(param,"PauModel")&& !created) { pau_model=value; return TRUE; }

	else if (!strcmp(param,"PauNSilab")) pau_nsilab=d;

	// DurMean realmente se gestiona en la prosodia. Aqui espiamos su valor :)
	else if (!strcmp(param,"DurMean")) {
		durmean=d;
		//inaki: para que el valor llegue al modulo de prediccion de la duracion, devolvemos false
		return FALSE;
	}
	else if (!strcmp(param,"BreathProb")) pbreath=d;


	else return FALSE;

	if (code) htts_error("LangEX_Pauses: invalid value for %s (%s)",param,value);
	return TRUE;
}

/**********************************************************/

const CHAR *LangEX_Pauses::get( const CHAR *param )
{
#define VALRET(x) { sprintf(buf,"%g",(double)x); buf_get=buf; return buf_get; }
	char buf[20];
	if (!strcmp(param,"PauModel")) return pau_model;
	if (!strcmp(param,"PauNSilab")) VALRET(pau_nsilab);
	if (!strcmp(param,"BreathProb")) VALRET(pbreath);



	return FALSE;
}

/**********************************************************/
#ifdef HTTS_PROSO_VAL
VOID LangEX_Pauses::utt_n_val_pause(UttPh & ut)//Aritz
{
	UttI q,r,s;

	int val_etiq;



	for(q=ut.wordFirst();q!=0;q=ut.wordNext(q))
		{
			//Hay que añadirle la etiqueta a la palabra anterior
			if(ut.cell(q).val_break)
			{
					val_etiq=ut.cell(q).val_break;
					r=ut.cellAddBefore(q);
					ut.cell(r).setPhone('_');
					//ut.cell(r).setPause(UPAUSE_SNEUTR);//Para que la pausa sea UPAUSE_SNEUTR
					ut.cell(r).setDur(val_etiq);


			}

		}


}
/*************************************************************************/
#endif
#endif