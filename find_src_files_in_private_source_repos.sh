#!/bin/bash
#WARNING: Use this script only if you know what you are doing. Probably you want to use the script copy_src_files_from_private_repos.sh instead to make specific changes.

#Script to initially find source files the directory tree of ahotts_common and libaho to create a set of copy instructions to create the plain public version of aHoTTS. 
#This script will not be maintained with the last additions in source files. Only use this script if you want to recreate the full copy script, but double-check the list of source files,
# and be aware that you will have perhaps to choose scpecific source files (because in few cases - eu_pos.cpp for instance) we have kept two versions
# Otherwise edit the script copy_src_files_from_private_repos if you want to make specific changes. ISC

#Ahotts_common source files
# Directory tree to search for files
SOURCE_DIR="../ahotts_common/src"
# Output directory where files will be copied
OUTPUT_DIR="./libhtts/src"
# List of files to copy
FILES_LIST=(
abbacr.hpp
apost.hpp
callback.cpp
callback.h
chartype.c
chartype.h
choputi.c
choputi.h
chset.c
chset.h
comp.cpp
comp.hpp
ctlist.cpp
ctlist.hpp
datehilvl.hpp
decli.cpp
es_abbacr.cpp
es_apost.cpp
es_cap.cpp
es_categ.cpp
es_comp.cpp
es_dateexp.cpp
es_datehilvl.cpp
es_dur1.cpp
es_dur2.cpp
es_emph.cpp
es_gf.cpp
es_hdic.cpp
es_hdic.hpp
es_ling.cpp
es_lingp.hpp
es_normal.cpp
es_numexp.cpp
es_numhilvl.cpp
es_pau2.cpp
es_pause.cpp
es_percent.cpp
es_phtr.cpp
es_pos.cpp
es_pos.hpp
es_pow1.cpp
es_pronun.cpp
es_proso.cpp
es_pth1.cpp
es_romanhilvl.cpp
es_speller.cpp
es_stre.cpp
es_syl.cpp
es_t2l.hpp
es_timeexp.cpp
es_units.cpp
es_uti.cpp
es_w2ph.cpp
es_wrdch.cpp
eu_abbacr.cpp
eu_apost.cpp
eu_cap.cpp
eu_categ.cpp
eu_comp.cpp
eu_dateexp.cpp
eu_datehilvl.cpp
eu_decli.cpp
eu_dur1.cpp
eu_dur2.cpp
eu_emph.cpp
eu_gf.cpp
eu_hdic.cpp
eu_hdic.hpp
eu_ling.cpp
eu_lingp.hpp
eu_mrk_tf.cpp
eu_normal.cpp
eu_numexpafterpoint.cpp
eu_numexp.cpp
eu_numhilvl.cpp
eu_pau1.cpp
eu_pause.cpp
eu_percent.cpp
eu_phtr.cpp
eu_pos.cpp
eu_pos.hpp
eu_pow1.cpp
eu_pronun.cpp
eu_proso.cpp
eu_pth1.cpp
eu_ptuti.cpp
eu_romanhilvl.cpp
eu_speller.cpp
eu_stre.cpp
eu_stuti.cpp
eu_syl.cpp
eu_t2l.hpp
eu_timeexp.cpp
eu_units.cpp
eu_uti.cpp
eu_w2ph.cpp
eu_wrdch.cpp
galdeg.cpp
gfadi.cpp
gfize.cpp
gfpau.cpp
hdic_do.cpp
hdic.hpp
hdic_io.cpp
HTS_ahocoder.c
HTS_audio.c
hts.cpp
HTS_engine.c
HTS_engine.h
HTS_gstream.c
HTS_hidden.h
hts.hpp
HTS_label.c
HTS_misc.c
HTS_model.c
HTS_pstream.c
HTS_sstream.c
HTS_vocoder.c
htts_cfg.h
httsdo.cpp
httsdo.hpp
htts.hpp
htts_io.cpp
httsmsg.c
httsmsg.h
io.cpp
isofilt.c
isofilt.h
lingp.hpp
numhilvl.cpp
numhilvl.hpp
percent.cpp
percent.hpp
phmap.cpp
phmap.hpp
phone.c
phone.h
pos1.cpp
poscases.cpp
pronun.hpp
roman.c
roman.h
romanhilvl.cpp
romanhilvl.hpp
sca_pau.cpp
scapedo.cpp
scapedo.hpp
scapeseq.cpp
scapeseq.hpp
symbolexp.c
symbolexp.h
t2l.cpp
t2l.hpp
t2u_do.cpp
t2u.hpp
t2u_io.cpp
timehilvl.cpp
timehilvl.hpp
tnor.h
u2w.cpp
u2w.hpp
units.cpp
units.hpp
utt.cpp
uttdph.hpp
utt.hpp
uttph.cpp
uttph.hpp
uttws.cpp
uttws.hpp
virtual.cpp
wordchop.cpp
wordchop.hpp
wsdump.cpp
wsdump.hpp
xx_uti.cpp
xx_uti.hpp

)



# Iterate over the list of files
for file in "${FILES_LIST[@]}"; do
  # Find the file in the source directory
  found_file=$(find "$SOURCE_DIR" -type f -name "$file" 2>/dev/null)

  if [ -n "$found_file" ]; then
    # Symlink the file to the output directory
    echo "cp $found_file $OUTPUT_DIR"
  else
    echo "Warning: $file not found in $SOURCE_DIR"
  fi
done

# Directory tree to search for files
SOURCE_DIR="../ahotts_common/extern/libaho/src"
# Output directory where files will be copied
OUTPUT_DIR="./libhtts/src"
# List of files to copy
FILES_LIST=(
afaho1.cpp
afaho2.cpp
afauto.cpp
afhak.cpp
afnist.cpp
afraw.cpp
aftei.cpp
aftxh.cpp
afwav.cpp
afwav_0.cpp
afwav_1.cpp
afwav_i.hpp 
arch.h
cabcod.h 
cabctrl.c
cabctrl.h 
cabdef0.h 
cabdef1.h 
cabecer.c
cabecer.h 
caudio.cpp
caudio.hpp 
caudiof.cpp
caudiox.hpp
clargs.c
clargs.h 
fblock.cpp
fblock.hpp 
kindof.hpp
listt.cpp
listt.hpp
listt_0.cpp
listt_1.cpp
listt_2.cpp
listt_i.hpp
mark.cpp
mark.hpp
mark_0.cpp
mark_3.cpp
samp.cpp
samp.hpp
samp_0.cpp
spl.h
spl10.c
spli.h
spltdef.h
string.cpp
string.hpp
string_gcc.cpp
string_gcc.hpp 
strl.cpp
strl.cpp
strl.hpp
strl.hpp
strl_0.cpp
strl_0.cpp
strl_2.cpp
strl_3.cpp
strl_3.cpp
tdef.h
uti.h
uti_die.c
uti_end.c
uti_file.c
uti_math.c
uti_misc.c
uti_path.c
uti_str.c
wrkbuff.c
wrkbuff.h
)



# Iterate over the list of files
for file in "${FILES_LIST[@]}"; do
  # Find the file in the source directory
  found_file=$(find "$SOURCE_DIR" -type f -name "$file" 2>/dev/null)

  if [ -n "$found_file" ]; then

    echo "cp $found_file $OUTPUT_DIR"
  else
    echo "Warning: $file not found in $SOURCE_DIR"
  fi
done



echo "All files processed."