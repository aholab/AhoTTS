
/**********************************************************/
/*/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\*/
/*
(C) 1997 TSR/Aholab - ETSII/IT Bilbao (UPV/EHU)

Nombre fuente................ ex_ling.cpp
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
Metodos de {{LangEX_LingP}} que gestionan el preprocesado linguistico
completo .
</DOC>
===========================================================
*/
/*/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\*/
/**********************************************************/

#include "ex_lingp.hpp"
#include "uti.h"


#ifdef HTTS_LANG_EX

/**********************************************************/

BOOL LangEX_LingP::create( VOID )
{
	BOOL ret=TRUE;
	//ret = ret && pos.create();
	//#ifndef MODULE_1

	ret = ret && pauses.create();
	//ret = ret && prosod.create();
	//ret = ret && map.create();
	//#endif
	return ret ;
}

/**********************************************************/

VOID LangEX_LingP::utt_lingp( Utt *ut)
{
	assert(ut->isKindOf("UttWS"));
	#ifndef MODULE_1	
	//printf("ASDAS1 \n");
	pauses.utt_pauses(*(UttWS*)ut);
	//printf("ASDAS2 \n");
	assert(ut->isKindOf("UttPh"));
	phtr.set_wrapper(miWrapper);
	phtr.utt_w2phtr(*(UttPh*)ut);
	


	#endif
}

/**********************************************************/

/**********************************************************/

/**********************************************************/

VOID LangEX_LingP::utt_pauses( Utt *ut )
{
	assert(ut->isKindOf("UttWS"));
	pauses.utt_pauses(*(UttWS*)ut);
}

/**********************************************************/

VOID LangEX_LingP::utt_phtrans( Utt *ut )
{
	assert(ut->isKindOf("UttPh"));
	phtr.utt_w2phtr(*(UttPh*)ut);
}

/**********************************************************/

/**********************************************************/

//VOID LangES_LingP::utt_map( Utt *ut )
//{
//	assert(ut->isKindOf("UttPh"));
//	map.utt_phmap(*(UttPh*)ut);
//}



/**********************************************************/

BOOL LangEX_LingP::set( const CHAR *param, const CHAR * value )
{
	BOOL ret=FALSE;
//	if (!strcmp(param,"PhTKatamotz")) {
//                phtr.setPhTKatamotz(str2bool(value,TRUE));
//                return TRUE;
//        }
//
//	#ifndef MODULE_1
	ret = ret || pauses.set(param,value);
//	ret = ret || prosod.set(param,value);
//	ret = ret || map.set(param,value);
	//if (!strcmp(param,"PhTSpeaker")) {//INAKI: speaker dependent transcription
	//	phtr.setPhTSpeaker(value);
	//		return TRUE;
	//}
	//#endif
	return ret;
}

/**********************************************************/

const CHAR *LangEX_LingP::get( const CHAR *param )
{	
	#ifndef MODULE_1
	const CHAR *s;
	//if (!strcmp(param,"PhTSpeaker")) {//INAKI: speaker dependent transcription
	//	s=phtr.getPhTSpeaker();
	//	if(s) return s;
	//}
	s=pauses.get(param); if (s) return s;
//	s=prosod.get(param); if (s) return s;
//	s=map.get(param); if (s) return s;
	#endif
	return NULL;
}

/**********************************************************/
#endif