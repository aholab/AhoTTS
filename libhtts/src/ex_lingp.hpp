#ifndef __EX_LINGP_HPP__
#define __EX_LINGP_HPP__


/**********************************************************/
/*/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\*/
/*
(C) 1997 TSR/Aholab - ETSII/IT Bilbao (UPV/EHU)

Nombre fuente................ ex_lingp.hpp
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
#include "htts_cfg.h" //INAKI
#include "lingp.hpp"
#include "phone.h"
#include "wrapper.hpp"



#ifdef HTTS_LANG_EX

/**********************************************************/
/*
class LangEX_PhUti {
public:
	static UttI syllable_vowel( UttPh &u, UttI syl );
	static UttI syllable_xvowel( UttPh &u, UttI syl );
	static BOOL phIsVowel( Phone ph );
	static BOOL phIsValidCC( Phone ph1, Phone ph2 );
	static BOOL phIsDiptongo( Phone ph1, Phone ph2, Stress acc1, Stress acc2 );
	static BOOL phIsTriptongo( Phone ph1, Phone ph2, Phone ph3,
			Stress acc1, Stress acc3 );
};
*/
/**********************************************************/
//class LangEX_POS {
//	private:
//		BOOL created;
//
//public:
//	BOOL create(VOID);
//	BOOL set( const CHAR *param, const CHAR *val );
//	const CHAR *get( const CHAR *param );
//};
/**********************************************************/

class LangEX_Pauses {
private:
	BOOL created;
	String buf_get;

public:
	LangEX_Pauses( VOID );
	~LangEX_Pauses();
	BOOL create(VOID);


	BOOL set( const CHAR *param, const CHAR *val );
	const CHAR *get( const CHAR *param );

	VOID utt_pauses(UttWS & ut);
	#ifdef HTTS_PROSO_VAL
	VOID utt_n_val_pause(UttPh& ut);//Aritz
	#endif

private:

	VOID utt_pau1( UttWS &ut );




protected:
	DOUBLE pau_nsilab;
	DOUBLE durmean;
	DOUBLE pbreath; // probabilidad breath

	String pau_model;
};

/**********************************************************/

class LangEX_PhTrans {
private:
	String pht_speaker; //INAKI: speaker dependent transcriptions
	wrapper *miWrapper;	
public:
	LangEX_PhTrans( VOID ) { }
	BOOL set_wrapper( wrapper *val );
	VOID utt_w2phtr(UttPh & ut);
	//----------------------------------------------------------------------------------
	//VOID setPhTSpeaker( const char *speaker ) { pht_speaker=speaker; }//INAKI:
	//const char *getPhTSpeaker( VOID ) { return pht_speaker; }//INAKI: speaker dependent transcriptions
private:
    VOID pause_ch2ph(UttPh & u, UttI senp);
};


/**********************************************************/





/**********************************************************/

class LangEX_LingP : public LingP {
private:
	LangEX_PhTrans phtr;
	LangEX_Pauses  pauses;
	
public:

	virtual ~LangEX_LingP() {}; //needed to remove a warning
	BOOL create( VOID );



	VOID utt_pos( Utt *u ){};
	VOID utt_pauses( Utt *u );
	VOID utt_prosod( Utt *u ){};
	VOID utt_map( Utt *u ){};


	VOID utt_lingp( Utt *u );
	VOID utt_phtrans( Utt *u );
	BOOL set( const CHAR *param, const CHAR *val );
	const CHAR *get( const CHAR *param );
};

/**********************************************************/
/* tipos de Part of Speech: */
/*enum {
	POS_ES_NONE				=	0x00000,
	POS_ES_SUSP_VERB		=	0x00001,
	POS_ES_SUSP_IND			=	0x00002,
	POS_ES_SUSP_NPV			=	0x00004,
	POS_ES_DEMO_NOVERB		=	0x00008,
	POS_ES_DEMO_IND			=	0x00010,
	POS_ES_POSE_NOVERB		=	0x00020,
	POS_ES_POSE_IND			=	0x00040,
	POS_ES_RELA				=	0x00080,
	POS_ES_RELIE			=	0x00100,
	POS_ES_INDNUM_NOVERB	 =	0x00200,
	POS_ES_INDNUM_IND		=	0x00400,
	POS_ES_CARD_NOVERB		=	0x00800,
	POS_ES_CARD_IND			=	0x01000,
	POS_ES_ADVE				=	0x02000,
	POS_ES_PREP				=	0x04000,
	POS_ES_CONJ				=	0x08000,
	POS_ES_VERB_SIMP		=	0x10000,
	POS_ES_VERB_SIMP_DEBIL	=	0x10001,
	POS_ES_VERB_COMP		=	0x10010,
	POS_ES_VERB_GERU		=	0x10020,
	POS_ES_VERB_PPIO		=	0x10040,
	POS_ES_VERB_ENCL		=	0x10080,
	POS_ES_VERB_IR1C		=	0x10100,
	POS_ES_VERB_IR2C		=	0x10200,
	POS_ES_VERB_IR3C		=	0x10400,
	POS_ES_VERB_IICC		=	0x10800,
	POS_ES_OTRO_SUST		=	0x20000,
	POS_ES_ADJ				=	0x40000, //se le añade el POS de adjetivo
};

*/
/**********************************************************/

#endif //oj quitado

/*tipos de grupos funcionales*/
/*enum {
	GF_ES_NONE=0,
	GF_ES_MUY_BAJO,
	GF_ES_BAJO, // 2
	GF_ES_MEDIO,
	GF_ES_NORMAL, // 4
	GF_ES_ALTO,
	GF_ES_MUY_ALTO,
	GF_ES_EXTREMO	//7
};*/
#endif