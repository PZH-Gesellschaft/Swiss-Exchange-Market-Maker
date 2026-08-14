###############################
### Autor: Reymon Dev       ###
### Datum: 08. August. 2026 ###
### Aktua: 08. August. 2026 ###
### Lizenz: AGPL-3-or-later ###
###############################

#################
### Variables ###
#################

SOURCE_FILES_TWSORDER = []

####################
### Source Files ###
####################

SOURCE_FILES_TWSORDER_ROOT = files(
	'LimitOrder.cpp'
)

#####################################
### Control Source Files Addition ###
#####################################

SOURCE_FILES_TWSORDER += SOURCE_FILES_TWSORDER_ROOT

#################
### Libraries ###
#################

libTwsOrder_static = static_library(
	'TwsOrder',

	SOURCE_FILES_TWSORDER,

	dependencies: dependencies,
	include_directories: inc,

	pic: true,
	build_subdir: MESON_OUTPUT_LIBRARY,

	install: true,
	install_dir: MESON_INSTALL_LIBDIR
)

libTwsClient_shared = shared_library(
	'TwsClient',

	SOURCE_FILES_TWSORDER,

	dependencies: dependencies,
	include_directories: inc,

	version:   PROJETC_TWSCLIENT_VERSION,
	soversion: PROJETC_TWSCLIENT_SOVERSION,
	
	build_rpath: '$ORIGIN',
	install_rpath: '$ORIGIN:/usr/lib:/usr/local/lib',

	build_subdir: MESON_OUTPUT_LIBRARY,

	install: true,
	install_dir: MESON_INSTALL_LIBDIR
)