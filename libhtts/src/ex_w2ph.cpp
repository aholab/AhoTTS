
/**********************************************************/
/*/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\*/
/*
(C) 1997 TSR/Aholab - ETSII/IT Bilbao (UPV/EHU)

Nombre fuente................ ex_w2ph.cpp
Nombre paquete............... aHoTTS
Lenguaje fuente.............. C++
Estado....................... -
Dependencia Hard/OS.......... -
Codigo condicional........... -

Codificacion................. 
.............................

Version  dd/mm/aa  Autor     Proposito de la edicion
-------  --------  --------  -----------------------
0.0.1    08/06/25  ibon     Tratar marcas de silaba '-'.
0.0.0    08/02/24  jon     Codificacion inicial.

======================== Contenido ========================
<DOC>
Metodos de gestion de la conversion de palabras
a fonemas (pasando por letras).
</DOC>
===========================================================
*/
/*/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\*/
/**********************************************************/
#include <string.h>
#include <assert.h>
#include "chset.h"
#include "phone.h"

#include "ex_lingp.hpp"
#include "xx_uti.hpp"
#include "utt.hpp"



#ifdef HTTS_LANG_EX
#include "wrapper.hpp"

#define PROCESS_SYLLABLE   //ISC
/**********************************************************/


/**********************************************************/

/**********************************************************/

char* appendChar(const char* original, char newChar) {
    size_t originalLength = strlen(original);
    // Asignar memoria para el nuevo arreglo de caracteres
    char* result = (char*)malloc(originalLength + 2); // +1 for the new character, +1 for the null terminator
    if (result == nullptr) {
        // Si no se pudo asignar memoria, retorna nullptr
        return nullptr;
    }
    // Copiar contenido original
    strcpy(result, original);
    // Añadir nuevo caracter
    result[originalLength] = newChar;
    // Agregar terminador nulo
    result[originalLength + 1] = '\0';
    return result;
}

int lengthWithoutSpaces(const char *str) {
    int length = 0;
    while (*str) {
        if (*str != ' ') 
            length++;
        str++;
    }
    return length;
}

/**********************************************************/
BOOL LangEX_PhTrans::set_wrapper(wrapper *val )
{
	miWrapper=val;
	return TRUE;
}
/**********************************************************/
VOID LangEX_PhTrans::pause_ch2ph(UttPh & u, UttI senp)
{
#define CH(p)  u.cell(p).getChar()
#define SETPH(p,ph)  u.cell(p).setPhone(ph)
#define SETSTRESS(p) u.cell(p).setStress(USTRESS_TEXT)
#define SETSCHAR(p) u.cell(p).setChar(' ')
#define NEXT(p)  u.charNext(p,URANGE_PAUSE)
#define PREV(p)  u.charPrev(p,URANGE_PAUSE)
#define DEL(p)  NEXT(p)
#define PH(p)  u.cell(p).getPhone()
#define WD(p)  u.cell(p).getWord()

#ifdef PROCESS_SYLLABLE
#define SETSYL(p) u.cell(p).setSyllable(TRUE)
#endif


	char* original=  strdup("");

	UttI p, p2, p3;
	char ch, ch2, ch3;
	p = u.charFirst(senp, URANGE_PAUSE);
	p3=p;
	while (p) {
		ch = CH(p);
		p2 = NEXT(p);
		original = appendChar(original, ch);
		if (u.charIsLast(p, URANGE_WORD)) {
			original = appendChar(original, ' ' );
		}

		p=p2;
	}
	if (strlen(original) > 0) {
	
	char* resultado=  strdup("");
	resultado = miWrapper->transcribe(original);
	//	printf("\nTranscripcion: %s\n", resultado);


	/******************************/
	p = u.charFirst(senp, URANGE_PAUSE);
	int ori=lengthWithoutSpaces(WD(p));
	char* elemento = strtok(resultado, " ");
	int m=1;
	int setstress_flag=0;
	int setsyl_flag=0;
	//u.foutput(stdout);
	while (elemento != NULL && *elemento != '\0' && *elemento != '\n') {
		//printf("\nElemento: %s\n", elemento);
#ifdef PROCESS_SYLLABLE
				if(elemento[0]=='-'){
					setsyl_flag=1;
					//SETSYL(p);
				}else{
#endif
				if(elemento[0] == '\''){

					//SETSTRESS(p);
					setstress_flag=1;
					elemento[0]=elemento[1];
#ifdef PROCESS_SYLLABLE
				}					
#else 
				}else{
#endif
					if(m>ori){
						p=u.cellAddAfter(p3);
						SETSCHAR(p);
					}
					p2 = NEXT(p);	
					ch = CH(p);

					SETPH(p,(Phone) elemento[0]);
					if (setsyl_flag) {
						SETSYL(p);
						setsyl_flag=0;
					}	
					if (setstress_flag) {
						SETSTRESS(p);
						setstress_flag=0;
					}
					p3=p;
					p=p2;
					m=m+1;
				}
			
			char* elemento1 = strtok(NULL, " ");
			if (elemento1 == elemento ) {

				elemento=NULL;

			}else{
				elemento=elemento1;
			}
			if(elemento!= NULL && elemento[0] == '|'){
				p=u.wordNext(p3);
				ch = CH(p);
				m=1;
				ori=lengthWithoutSpaces(WD(p));
				char* elemento1 = strtok(NULL, " ");
				if (elemento1 == elemento ) {
					elemento=NULL;
				}else{
					elemento=elemento1;
				}
			}

	}
	//u.foutput(stdout);

	free(resultado); 
	}

    

   	p = u.charFirst(senp, URANGE_PAUSE);
	while (p) {
		ch = PH(p);
		p2 = NEXT(p);
		p=p2;
	}

    delete[] original;

#undef DEL
#undef SETPH
#undef NEXT
#undef PREV
}

/**********************************************************/

VOID LangEX_PhTrans::utt_w2phtr(UttPh & ut)
{
	//formatear entrada de u a txt
	UttI wo;
	// primero expandimos las palabras a letras
	for (wo=ut.wordFirst(); wo!=0; ) {
		UttI wn=ut.wordNext(wo);  // pre-fetch de next. mas rapido porque aun no esta expandido
		ut.word2Char(wo);

		wo=wn;
	}

	//uttDefaultSentence(ut);
	
	for (UttI se=ut.pausegrFirst(); se!=0; se=ut.pausegrNext(se)){
		pause_ch2ph(ut, se);//llamar al wrapper para realizar la transcripcion fonetica
	}

	uttPausePh(ut);

	//formatear la entrada del wrapper tipo txt con separacion entre fonemas por un espacio a u

}

#endif
