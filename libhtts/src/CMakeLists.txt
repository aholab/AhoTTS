#IF(UNIX)
#	add_definitions(-W -trigraphs)
#ENDIF(UNIX)
IF(MSVC)
    ADD_DEFINITIONS(/D _CRT_SECURE_NO_WARNINGS)
ENDIF(MSVC)
add_library(htts strl_3.cpp clargs.h clargs.c mark_3.cpp symbolexp.c symbolexp.h strl_0.cpp aftxh.cpp uti_misc.c eu_stuti.cpp abbacr.hpp afwav.cpp afwav_1.cpp afauto.cpp afaho1.cpp afnist.cpp afraw.cpp 
afhak.cpp listt.cpp listt_0.cpp listt_1.cpp listt_2.cpp listt_i.hpp uti_end.c mark.cpp uti_file.c uti_math.c spl10.c spl.h spli.h cabecer.c cabecer.h cabctrl.c cabctrl.h afaho2.cpp aftei.cpp afwav_0.cpp 
afwav_i.hpp apost.hpp arch.h callback.cpp callback.h caudio.cpp caudiof.cpp caudio.hpp caudiox.hpp chartype.c chartype.h choputi.c choputi.h chset.c chset.h comp.cpp comp.hpp ctlist.cpp ctlist.hpp 
decli.cpp es_abbacr.cpp es_apost.cpp es_cap.cpp es_categ.cpp es_comp.cpp es_dateexp.cpp es_datehilvl.cpp es_emph.cpp es_gf.cpp es_hdic.cpp es_hdic.hpp es_ling.cpp es_lingp.hpp es_normal.cpp es_numexp.cpp 
es_numhilvl.cpp es_pau2.cpp es_pause.cpp es_percent.cpp es_phtr.cpp es_pos.cpp es_pos.hpp es_pronun.cpp es_romanhilvl.cpp es_speller.cpp es_stre.cpp es_syl.cpp es_t2l.hpp es_timeexp.cpp es_units.cpp es_uti.cpp 
es_w2ph.cpp es_wrdch.cpp eu_abbacr.cpp eu_apost.cpp eu_cap.cpp eu_categ.cpp eu_comp.cpp eu_dateexp.cpp eu_datehilvl.cpp eu_decli.cpp eu_emph.cpp eu_gf.cpp eu_hdic.cpp eu_hdic.hpp eu_ling.cpp eu_lingp.hpp 
eu_mrk_tf.cpp eu_normal.cpp eu_numexpafterpoint.cpp eu_numexp.cpp eu_numhilvl.cpp eu_pau1.cpp eu_pause.cpp eu_percent.cpp eu_phtr.cpp eu_pos.cpp eu_pos.hpp eu_pronun.cpp eu_ptuti.cpp eu_romanhilvl.cpp 
eu_speller.cpp eu_stre.cpp eu_syl.cpp eu_t2l.hpp eu_timeexp.cpp eu_units.cpp eu_uti.cpp eu_w2ph.cpp eu_wrdch.cpp fblock.cpp fblock.hpp galdeg.cpp gfadi.cpp gfize.cpp gfpau.cpp hdic_do.cpp hdic.hpp hdic_io.cpp 
HTS_ahocoder.c HTS_audio.c HTS_engine.c HTS_engine.h HTS_gstream.c HTS_hidden.h hts.hpp HTS_label.c HTS_misc.c HTS_model.c HTS_pstream.c HTS_sstream.c HTS_vocoder.c hts.cpp htts_cfg.h httsdo.cpp httsdo.hpp htts.hpp 
htts_io.cpp httsmsg.c httsmsg.h io.cpp isofilt.c isofilt.h kindof.hpp lingp.hpp listt.hpp mark.hpp mark_0.cpp numhilvl.cpp numhilvl.hpp percent.cpp percent.hpp phmap.cpp phmap.hpp phone.c phone.h pos1.cpp poscases.cpp 
pronun.hpp roman.c roman.h romanhilvl.cpp romanhilvl.hpp samp_0.cpp samp.cpp samp.hpp sca_pau.cpp scapedo.cpp scapedo.hpp scapeseq.cpp scapeseq.hpp string.cpp string_gcc.cpp string_gcc.hpp string.hpp strl.hpp strl.cpp 
strl_2.cpp symbolexp.c symbolexp.h t2l.cpp t2l.hpp t2u_do.cpp t2u.hpp t2u_io.cpp tdef.h timehilvl.cpp timehilvl.hpp tnor.h u2w.cpp u2w.hpp units.cpp units.hpp uti.h uti_die.c uti_path.c uti_str.c utt.cpp uttdph.hpp 
utt.hpp uttph.cpp uttph.hpp uttws.cpp uttws.hpp virtual.cpp wordchop.cpp wordchop.hpp wrkbuff.h wrkbuff.c wsdump.cpp wsdump.hpp xx_uti.cpp xx_uti.hpp eu_dur1.cpp eu_proso.cpp eu_dur2.cpp eu_pth1.cpp eu_pow1.cpp 
es_proso.cpp es_dur1.cpp es_dur2.cpp es_pth1.cpp es_pow1.cpp vits.cpp vits.hpp extlangling_ca.hpp extlangling_gl.hpp wrapper.cpp wrapper.hpp ex_ling.cpp ex_lingp.hpp ex_pau1.cpp ex_pause.cpp ex_w2ph.cpp sust.cpp
tfil_do.cpp tfil_io.cpp tfil.hpp)

target_include_directories(htts
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/../include
)

target_link_libraries(htts
    PRIVATE
        onnxruntime
)



install(TARGETS htts 
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
)
# Copiar ONNX Runtime al mismo directorio lib
get_target_property(ONNX_DIR onnxruntime INTERFACE_ONNXRUNTIME_SOURCE_DIR)


install(
    FILES ${ONNX_DIR}/lib/libonnxruntime.so
    DESTINATION lib
)

