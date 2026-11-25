/******************************************************************************/
/*/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/

AhoTTS: A Text-To-Speech system for Basque* and Spanish*,
developed by Aholab Signal Processing Laboratory at the
University of the Basque Country (UPV/EHU). Its acoustic engine is based on
hts_engine' and it uses AhoCoder* as vocoder.
(Read COPYRIGHT_and_LICENSE_code.txt for more details)
--------------------------------------------------------------------------------

Linguistic processing for Basque and Spanish, Vocoder (Ahocoder) and
integration by Aholab UPV/EHU.

*AhoCoder is an HNM-based vocoder for Statistical Synthesizers
http://aholab.ehu.es/ahocoder/

++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

Copyrights:
	1997-2012  Aholab Signal Processing Laboratory, University of the Basque
	 Country (UPV/EHU)
    *2011-2012 Aholab Signal Processing Laboratory, University of the Basque
	  Country (UPV/EHU)

++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

Licenses:
	GPL-3.0+
	*GPL-3.0+
	'Modified BSD (Compatible with GNU GPL)

++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

GPL-3.0+
 This program is free software: you can redistribute it and/or modify
 it under the terms of the GNU General Public License as published by
 the Free Software Foundation, either version 3 of the License, or
 (at your option) any later version.
 .
 This package is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 GNU General Public License for more details.
 .
 You should have received a copy of the GNU General Public License
 along with this program. If not, see <http://www.gnu.org/licenses/>.
 .
 On Debian systems, the complete text of the GNU General
 Public License version 3 can be found in /usr/share/common-licenses/GPL-3.

//\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\*/
/******************************************************************************/
#ifndef __VITSSYN_HPP__
#define __VITSSYN_HPP__
/**********************************************************/
//    FUNCIONES PARA LA síntesis por HMM utilizando VITS
/**********************************************************/
/*/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\*/
/*
(C) 2023 Aholab - ETSII/IT Bilbao (UPV/EHU)

Nombre fuente................ taco.hpp
Nombre paquete............... aHoTTS
Lenguaje fuente.............. C++
Estado....................... -
Dependencia Hard/OS.......... -
Codigo condicional........... -



Version  dd/mm/aa  Autor     Proposito de la edicion
-------  --------  --------  -----------------------
0.0.1	 22/06/24  Jon       Añadir Idioma velocidad R	
0.0.0    03/08/23	 Inigo     Codificacion inicial.

======================== Contenido ========================
<DOC>
</DOC>
===========================================================
*/
/*/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\*/
/**********************************************************/
#include "htts_cfg.h"
#ifdef HTTS_METHOD_VITS
#include "u2w.hpp"
//#include "kindof.hpp"
//#include "tdef.h"
//#include "mark.hpp"

#include "strl.hpp"
#include "uttws.hpp"
#include "uttph.hpp"
//#include "uttdph.hpp"
//#include "uttps.hpp"
//#include "eu_hdic.hpp"
//#include "eu_lingp.hpp"
//#include "en_lingp.hpp"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//#include <xalloc.h>
//#include "str2win.h"
//#include "aholib.hpp"

#include <onnxruntime_cxx_api.h>
#include <vector>
#include <fstream>
#include <string>
#include <algorithm>
#include "uti.h"

#include <sstream>
#include <cmath>

class VITS_U2W : public Utt2Wav {
protected:
	char *Language;

   /* global parameter */
    int sampling_rate;
    int audio_buff_size;
    double  r=1;

  	UttPh *ut;
	int SRate;

	/********sintesis*//////////
	//CAudioFile h;					//.wav de salida, .wav donde se encuentran los semifonemas
	INT16 muestra;					//para leer muestras de ficheros

	long num_muestras;			//numero de muestras del resultado = columnas de array
	Ort::Env env;

#ifdef _WIN32
    wchar_t* vits_path;
#else
    char vits_path[5000];
#endif
  BOOL voice;

    Ort::Session vits_session{nullptr};

protected:

  virtual VOID reset (VOID);
  BOOL xinput (Utt *u);
  virtual BOOL doNext (BOOL flush);
  //virtual VOID shiftedWav (INT n);

public:
   VITS_U2W ( VOID );
  ~VITS_U2W ( );
   virtual BOOL create (const char * lang);
   virtual BOOL set (const CHAR * param, const CHAR* val);
  const CHAR* get (const CHAR * param);
  virtual VOID shiftedWav( INT n );
    std::vector<int64_t> pho2vits(UttPh *u);
  short int * xinput_labels (Utt *u, int  *num_muestras);

private:
  std::vector<float> generateSilence(int num);
};
#endif
#endif
