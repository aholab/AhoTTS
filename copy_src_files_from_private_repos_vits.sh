
#  WARNING: do not use this script. This was used only once to create the initial version of aHoTTS public repo. Some of the source files have been modified later in the public repo, and thus cannot be recopied from the private repos without propagating the modifications.
# ISC
# copy_src_files_from_private_repos.sh
# This script copies source files from the private repositories 'ahotts_common' and 'libaho' to the local 'libhtts/src and include' directory to create the public aHoTTS repo.
# Update this file if new source files are added to the private repositories that need to be included in 'libhtts/src'.
# This is the source of truth for the list of public source files
 # Create the output directory if it doesn't exist


cp ../ahotts_common/src/vits/vits.cpp ./libhtts/src
cp ../ahotts_common/src/vits/vits.hpp ./libhtts/src




ln -s libhtts/src/vits.hpp libhtts/include/

echo "All files processed."