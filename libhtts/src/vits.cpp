/**********************************************************/
//    FUNCIONES PARA LA SINTESIS CON HMM
/**********************************************************/
/*/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\*/
/*
(C) 2023 Aholab - ETSII/IT Bilbao (UPV/EHU)

Nombre fuente................ taco.cpp
Nombre paquete............... aHoTTS
Lenguaje fuente.............. C++
Estado....................... -
Dependencia Hard/OS.......... -
Codigo condicional........... -



Version  dd/mm/aa  Autor             Proposito de la edicion
-------  --------  --------          -----------------------
0.0.1	 22/06/24  Jon       Añadir Idioma velocidad R y Idioma externo
0.0.0    03/08/23  Inigo Pikabea     Codificacion inicial.

======================== Contenido ========================
<DOC>
</DOC>
===========================================================
*/
/*/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\*/
/**********************************************************/

/************************************************************************************************************************/
#include "vits.hpp"

#define SILPOW 10e-4 // Silence level
#define SILDUR 13230 // Silence duration (samples)

VITS_U2W::VITS_U2W(VOID )
{
    //inicializar variables

   /* global parameter */
    sampling_rate = 22050;
    audio_buff_size = 2205;
    //voice_path = "  ";
    voice = FALSE;

// #ifdef HTTS_INTERFACE_WAVEMARKS
//     markMode="";
//     mrkOnDOW = FALSE;
//     mrkOnDph = FALSE;
//     mrkOnPh = FALSE;
//     mrkOnOLA = FALSE;
//     mrkUsePrefix = FALSE;
// #endif
}
/************************************************************************************************************************/
VITS_U2W::~VITS_U2W( VOID )
{
   //liberar memoria
	free(Language);
}
/************************************************************************************************************************/
BOOL VITS_U2W::create( const char * Lang)
{
    if(voice == TRUE){

        if (!xcreate()) return FALSE;

        #ifdef HTTS_INTERFACE_WAVEMARKS
            mrkl.setSRate(SRate);  // configurar frec. muestreo en lista de marcas //corregir lo de 16000
        #endif

        reset();

        // Inicializamos modelo ONNX
        #ifdef _WIN32
            //auto encoder_path2 = L"data_tts/voices/aintz_eu/encoder.onnx";
            vits_session = Ort::Session(env, (const ORTCHAR_T*) vits_path, Ort::SessionOptions{ nullptr });
        #else
            vits_session = Ort::Session(env, vits_path, Ort::SessionOptions{ nullptr });
        #endif

    }
    else Language=strdup(Lang);

    return TRUE;

}
/************************************************************************************************************************/
VOID VITS_U2W::reset (VOID)
{
    ut=NULL;

}
/************************************************************************************************************************/
BOOL VITS_U2W::xinput (Utt *u) {

    // Informacion para ONNX
    Ort::AllocatorWithDefaultOptions ort_alloc;
	Ort::RunOptions runOptions;
    auto memory_info = Ort::MemoryInfo::CreateCpu(OrtDeviceAllocator, OrtMemTypeCPU);

    // Pasamos a formato requerido por vits ONNX
    ut=(UttPh*)u;
    std::vector<int64_t> sequences = pho2vits(ut);

    #if defined(_WIN32)
        std::vector<int64_t> sequences_dim{1, (long long) sequences.size()};
        std::vector<int64_t> sequence_lengths{ (long long) sequences.size()};
    #elif defined(__ANDROID__)
        std::vector<int64_t> sequences_dim{1, (long) sequences.size()};
        std::vector<int64_t> sequence_lengths{(long)sequences.size()};
    #else
        std::vector<int64_t> sequences_dim{1, sequences.size()};
        std::vector<int64_t> sequence_lengths{sequences.size()};
    #endif
    std::vector<int64_t> sequence_lengths_dim{1};
    float scales[3] = {0.6669999957084656, static_cast<float>(1.0/r), 0.800000011920929};
    std::vector<int64_t> scales_dim{1, 3};

    const char* input_vits_node_names[] = {"input", "input_lengths", "scales"};
    const char* output_vits_node_names[] = {"output"};

    auto sequences_tensor = Ort::Value::CreateTensor<int64_t>(memory_info, sequences.data(), sequences.size(), sequences_dim.data(), sequences_dim.size());
    auto sequence_lengths_tensor = Ort::Value::CreateTensor<int64_t>(memory_info, sequence_lengths.data(), sequence_lengths.size() , sequence_lengths_dim.data() , sequence_lengths_dim.size());
    auto scales_tensor = Ort::Value::CreateTensor<float>(memory_info, scales, sizeof(scales) / sizeof(float) , scales_dim.data() , scales_dim.size());
    Ort::Value input_vits_tensor[] = { std::move(sequences_tensor), std::move(sequence_lengths_tensor), std::move(scales_tensor) };
    auto output_vits_tensors =  vits_session.Run(runOptions, input_vits_node_names, input_vits_tensor, sizeof(input_vits_node_names) / sizeof(const char*), output_vits_node_names, sizeof(output_vits_node_names) / sizeof(const char*));

    float* final_output = output_vits_tensors[0].GetTensorMutableData<float>();
    std::vector<int64_t> final_output_shape = output_vits_tensors[0].GetTensorTypeAndShapeInfo().GetShape();

    // Anadimos silencio al final de cada frase
    short temp;
    std::vector<float> silence = generateSilence(SILDUR);

    //reservar memoria
	setBufSize(final_output_shape[2] + silence.size(), 0);
	for(int i = 0; i < final_output_shape[2] ; ++i){
		//temp = HTS_GStreamSet_get_speech(&(engine.gss), i);
		wav_buf[ i ] = double ( final_output[i] );
	}
    for(int i = 0; i < silence.size() ; ++i){
		//temp = HTS_GStreamSet_get_speech(&(engine.gss), i);
		wav_buf[ final_output_shape[2] + i ] = double ( silence[i] );
	}
	wav_nready= final_output_shape[2] + silence.size() ;
    wav_nused= final_output_shape[2] + silence.size() ;
    wav_nlen=0;

    return TRUE;
}
/************************************************************************************************************************/
/************************************************************************************************************************/
short int * VITS_U2W::xinput_labels (Utt *u, int  *num_muestras){

    // Informacion para ONNX
    Ort::AllocatorWithDefaultOptions ort_alloc;
	Ort::RunOptions runOptions;
    auto memory_info = Ort::MemoryInfo::CreateCpu(OrtDeviceAllocator, OrtMemTypeCPU);

    // Pasamos a formato requerido por vits ONNX
    ut=(UttPh*)u;
    std::vector<int64_t> sequences = pho2vits(ut);

    #if defined(_WIN32)
        std::vector<int64_t> sequences_dim{1, (long long) sequences.size()};
        std::vector<int64_t> sequence_lengths{ (long long) sequences.size()};
    #elif defined(__ANDROID__)
        std::vector<int64_t> sequences_dim{1, (long) sequences.size()};
        std::vector<int64_t> sequence_lengths{(long)sequences.size()};
    #else
        std::vector<int64_t> sequences_dim{1, sequences.size()};
        std::vector<int64_t> sequence_lengths{sequences.size()};
    #endif
    std::vector<int64_t> sequence_lengths_dim{1};
   
    float scales[3] = {0.6669999957084656, static_cast<float>(1.0/r), 0.800000011920929};
    std::vector<int64_t> scales_dim{1, 3};

    const char* input_vits_node_names[] = {"input", "input_lengths", "scales"};
    const char* output_vits_node_names[] = {"output"};

    auto sequences_tensor = Ort::Value::CreateTensor<int64_t>(memory_info, sequences.data(), sequences.size(), sequences_dim.data(), sequences_dim.size());
    auto sequence_lengths_tensor = Ort::Value::CreateTensor<int64_t>(memory_info, sequence_lengths.data(), sequence_lengths.size() , sequence_lengths_dim.data() , sequence_lengths_dim.size());
    auto scales_tensor = Ort::Value::CreateTensor<float>(memory_info, scales, sizeof(scales) / sizeof(float) , scales_dim.data() , scales_dim.size());
    Ort::Value input_vits_tensor[] = { std::move(sequences_tensor), std::move(sequence_lengths_tensor), std::move(scales_tensor) };
    auto output_vits_tensors =  vits_session.Run(runOptions, input_vits_node_names, input_vits_tensor, sizeof(input_vits_node_names) / sizeof(const char*), output_vits_node_names, sizeof(output_vits_node_names) / sizeof(const char*));

    float* final_output = output_vits_tensors[0].GetTensorMutableData<float>();
    std::vector<int64_t> final_output_shape = output_vits_tensors[0].GetTensorTypeAndShapeInfo().GetShape();

    // Anadimos silencio al final de cada frase
    *num_muestras= final_output_shape[2] + SILDUR;
    short *wav_buffer = (short *)malloc(sizeof(short) * ((*num_muestras) + SILDUR) );

    std::vector<float> silence = generateSilence(SILDUR);

    //reservar memoria
    setBufSize(final_output_shape[2] + SILDUR, 0);
    for(int i = 0; i < final_output_shape[2] ; ++i){
        wav_buffer[ i ] = short ( final_output[i] * (32768));
    }
    for(int i = 0; i < SILDUR ; ++i){
    //temp = HTS_GStreamSet_get_speech(&(engine.gss), i);
        wav_buffer[ final_output_shape[2] + i ] =  short ( silence[i] * (32768));
    }
    return wav_buffer;
}
/************************************************************************************************************************/
// SINTETIZA UN FONEMA
BOOL VITS_U2W::doNext(BOOL flush) {

    assert(!wav_nready);// solo llegamos aqui cuando no quedan mas muestras listas.
    if (!ut) return FALSE;
    reset();

    return FALSE;
}
/************************************************************************************************************************/
BOOL VITS_U2W::set( const CHAR* param, const CHAR* val )
{
    if(!strcmp(param,"s")){		//sampling frequency
		str2i(val, &sampling_rate);
		return TRUE;
	}
    else if (!strcmp(param, "z")){		//Audio buffer size
		str2i(val, &audio_buff_size);
		return TRUE;
	}
    else if (!strcmp(param, "r")){		//Audio buffer size
		str2d(val, &r);
		return TRUE;
	}
    else if (!strcmp(param, "voice_path")){  //Voice path
        
        #ifdef _WIN32
            char aux[5000];

            sprintf(aux, "%s/vits.onnx", val);
            vits_path = (wchar_t*)malloc(strlen(aux) * sizeof(wchar_t));
            mbstowcs(vits_path, aux, 5000);

        #else
            int len;

            strcpy(vits_path, val);   
            len = strlen(vits_path);
            strcpy(vits_path+len, "/vits.onnx");       
        #endif     

        voice = TRUE;
        create(nullptr);
        return TRUE;
    }
    return FALSE;
}
/************************************************************************************************************************/
const CHAR* VITS_U2W::get( const CHAR* param )
{
#define VALRET(x) {  const char *buf_get; char buf[20]; sprintf(buf,"%g",(double)x); buf_get=buf; return buf_get; }
    if(!strcmp(param,"s")){ VALRET(sampling_rate);}
    else if (!strcmp(param,"z")) { VALRET(audio_buff_size); }
    return NULL;
}
/************************************************************************************************************************/
VOID VITS_U2W::shiftedWav( INT n ) {
    if (!wav_buf) return;
    assert(wav_nused+n<=wav_len);
    if (!n) memset(wav_buf-wav_nlen,0,(wav_len+wav_nlen)*sizeof(DOUBLE));
    else
        memset(wav_buf+wav_nused,0,n*sizeof(DOUBLE));

}
/************************************************************************************************************************/
std::vector<int64_t> VITS_U2W::pho2vits(UttPh *u){

    // Tokens de simbolos (cada posicion es el valor correspondido)
    std::string symbols_eu[55] = {"@", "!", ",", ".", ":", ";", "?", "¡", "¿", "_", "|", "m","n","J","b","d","g","jj","I","L","l","r","rr","B","D","G","gj", "a","e","i","j","o","u","w","'a","'e","'i","'o","'u", "p", "t", "c", "k", "tS", "ts","ts`", "tz", "f", "T", "s","s`", "z", "S", "x"}; //OJO estos símbolos son SAMPA
    std::string symbols_es[53] = {"@", "!", ",", ".", ":", ";", "?", "¡", "¿", "_", "|", "m","n","J","b","d","g","jj","I","L","l","r","rr","B","D","G","gj", "a","e","i","j","o","u","w","'a","'e","'i","'o","'u", "p", "t", "c", "k", "tS", "ts", "tz", "f", "T", "s", "z", "S", "x"}; //OJO estos símbolos son SAMPA
    std::string symbols_ex[151] = {"*", "!", ",", ".", ":", ";", "?", "¡", "¿", "_", "|","@","0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m", "n", "o", "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z", "A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M", "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z", "'@","'0", "'1", "'2", "'3", "'4", "'5", "'6", "'7", "'8", "'9", "'a", "'b", "'c", "'d", "'e", "'f", "'g", "'h", "'i", "'j", "'k", "'l", "'m", "'n", "'o", "'p", "'q", "'r", "'s", "'t", "'u", "'v", "'w", "'x", "'y", "'z", "'A", "'B", "'C", "'D", "'E", "'F", "'G", "'H", "'I", "'J", "'K", "'L", "'M", "'N", "'O", "'P", "'Q", "'R", "'S", "'T", "'U", "'V", "'W", "'X", "'Y", "'Z"}; //OJO ESTOS SIMBOLOS SON UNICARACTER NO SAMPA
    //std::string symbols_ex2[79] = {"@", "!", ",", ".", ":", ";", "?", "¡", "¿", "_", "|","0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m", "n", "o", "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z", "A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M", "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z", "'a", "'e", "'i", "'o", "'u"};

    std::vector<std::string> sequences_vector;
    String Silabificado="";
    UttI pa, pi;
    std::string s;
    std::string pausa = ".";
    String aux;
    for(pi=((UttPh *)u)->wordFirst();pi!=0;pi=((UttPh *)u)->wordNext(pi)){
            for (pa = ((UttPh *)u)->phoneFirst(pi,URANGE_WORD); pa!= 0; pa = ((UttPh *)u)->phoneNext(pa,URANGE_WORD)) { //recorremos fonema a fonema dentro de la palabra
                    //printf("char %c phone &c \n",(char) u->cell(pa).getChar() ,(char) u->cell(pa).getPhone() );
                    s = "";
                    aux = (char) u->cell(pi).getSentence();
                    #ifdef _WIN32
                    if(aux != " " && aux!= "-" && aux!= ",") pausa = aux;
                    #else
                    if (aux != " " and aux != "-" and aux != ",") pausa = aux;
                    #endif  
                    if(((UttPh *)u)->cell(pa).getStress()!=USTRESS_NONE){
                            Silabificado += "'";
                            //printf("'");
                            s = "'";
                    } //no distingo entre USTRESS_TEXT y USTRESS_AUTO
                    /*
                    if (strcmp(phone_tosampa(((UttPh *)u)->cell(pa).getPhone()), "_") && strcmp(phone_tosampa(((UttPh *)u)->cell(pa).getPhone()), "")) {
                            Silabificado += phone_tosampa(((UttPh *)u)->cell(pa).getPhone());//pasamos de nuestro formato interno a sampa
                            Silabificado += " ";
                            //printf("%s ",  phone_tosampa(((UttPh *)u)->cell(pa).getPhone()));
                            s = s+ phone_tosampa(((UttPh *)u)->cell(pa).getPhone());
                            sequences_vector.push_back(s);
                            if(((UttPh *)u)->syllableNext(pa)){
                                    if(!((UttPh *)u)->phoneIsLast(pa,URANGE_WORD)){
                                            if(((UttPh *)u)->cell(((UttPh *)u)->phoneNext(pa,URANGE_WORD)).getSyllable()){
                                                    Silabificado += "- ";
                                                    //printf("- ");
                                            }//separamos las silabas con guiones
                                    }
                            }
                    }
                    */
                    if (strcmp(phone_tosampa(((UttPh *)u)->cell(pa).getPhone()), "_") && strcmp(phone_tosampa(((UttPh *)u)->cell(pa).getPhone()), "")) {
                           if(strcmp(Language, "ex") != 0) {//si no es idioma externo
                                Silabificado += phone_tosampa(((UttPh *)u)->cell(pa).getPhone());//pasamos de nuestro formato interno a sampa      
                                Silabificado += " ";
                                s +=phone_tosampa(((UttPh *)u)->cell(pa).getPhone());
                            }
                            else {    //si es idioma externo                
                                Silabificado += (((UttPh *)u)->cell(pa).getPhone());//mantenemos formato interno
                                Silabificado += " ";
                                s +=((UttPh *)u)->cell(pa).getPhone();
                            }

                            sequences_vector.push_back(s);
                            if(((UttPh *)u)->syllableNext(pa)){
                                    if(!((UttPh *)u)->phoneIsLast(pa,URANGE_WORD)){
                                            if(((UttPh *)u)->cell(((UttPh *)u)->phoneNext(pa,URANGE_WORD)).getSyllable()){
                                                    Silabificado += "- ";
                                                    //printf("- ");
                                            }//separamos las silabas con guiones
                                    }
                            }
                    }
                    //si son intermedias, sacamos
                    else if(pa != ((UttPh *)u)->phoneFirst() && pa != ((UttPh *)u)->phoneLast()){
                            //printf("| _ ");
                            sequences_vector.push_back("|");
                            sequences_vector.push_back("_");

                    }
            }
            if(((UttPh *)u)->wordNext(pi)){
                    Silabificado +="| ";
                    //printf("| ");
                    sequences_vector.push_back("|");

            }
    }
    // Incluimos la puntuacion final de la sentencia (?, !, ., etc)
    sequences_vector.push_back(pausa);

    std::vector<int64_t> sequences_token;
    int len_sym;
    if(strcmp(Language, "eu") == 0){
        len_sym = sizeof(symbols_eu) / sizeof(symbols_eu[0]);
        
        for(int i=0; i< sequences_vector.size(); i++){
            //printf("Secuencia: %s \n", sequences_vector[i].c_str());
            for(int j = 0; j < len_sym; j++)
            {
                if(symbols_eu[j].compare(sequences_vector[i]) == 0)
                {
                    //printf("Token: %s %d\n", symbols_eu[j].c_str(),j);
                    sequences_token.push_back(j);
                    break;
                }
            }
        }
    }
    else if(strcmp(Language, "es") == 0){
        len_sym = sizeof(symbols_es) / sizeof(symbols_es[0]);

        for(int i=0; i< sequences_vector.size(); i++){
            for(int j = 0; j < len_sym; j++)
            {
                if(symbols_es[j].compare(sequences_vector[i]) == 0)
                {
                    sequences_token.push_back(j);
                    break;
                }
            }
        }
    }
    else if(strcmp(Language, "ex") == 0){
        len_sym = sizeof(symbols_ex) / sizeof(symbols_ex[0]);

        for(int i=0; i< sequences_vector.size(); i++){
            for(int j = 0; j < len_sym; j++)
            {
                if(symbols_ex[j].compare(sequences_vector[i]) == 0)
                {
                    sequences_token.push_back(j);
                    break;
                }
            }
        }
    }
    // Requerido por vits: Añadir 0's entre cada valor de la secuencia. Tambien el principio y el final.
    std::vector<int64_t> result;

    // Añadir cero al principio del vector
    result.push_back(0);

    // Añadir cero entre cada elemento del vector original
    for (size_t i = 0; i < sequences_token.size(); i++) {
        result.push_back(sequences_token[i]);
        // Añadir cero solo si no es el último elemento
        if (i != sequences_token.size() - 1) {
            result.push_back(0);
        }
    }

    // Añadir cero al final del vector
    result.push_back(0);
/*ISC quitar    for (int i: result)
    std::cout << i << ' '; /*ISC*/
    return result;
}
/************************************************************************************************************************/
std::vector<float> VITS_U2W::generateSilence(int cant){

    std::vector<float> silence;
    for(int i=0; i< cant; i++){
        silence.push_back(std::rand() / RAND_MAX * SILPOW);
    }
    return silence;
}
