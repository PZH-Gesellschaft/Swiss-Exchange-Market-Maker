###############################
### Autor: Reymon Dev       ###
### Datum: 03/04/2026       ###
### Aktua: 14. August. 2026 ###
### Lizenz: AGPL-3-or-later ###
###############################

#################
### Variables ###
#################

SOURCE_FILES_TWSCLIENT = []

######################
### Subdirectories ###
######################

subdir('account')
subdir('advisor')
subdir('analysis')
subdir('bond')
subdir('client')
subdir('codes')
subdir('connection')
subdir('contract')
subdir('error')
subdir('historical')
subdir('id')
subdir('market')
subdir('miscellaneous')
subdir('news')
subdir('options')
subdir('orders')
subdir('other')
subdir('pnl')
subdir('portfolio')
subdir('price')
subdir('protobuf')
subdir('scanner')
subdir('system')
subdir('test')
subdir('ticker')
subdir('time')

# *****************
# *** Libraries ***
# *****************

libTwsClient_static = static_library(
	'TwsClient',

	SOURCE_FILES_TWSCLIENT,

	dependencies: dependencies,
	include_directories: inc,

	pic: true,
	build_subdir: MESON_OUTPUT_LIBRARY,

	install: true,
	install_dir: MESON_INSTALL_LIBDIR
)

libTwsClient_shared = shared_library(
	'TwsClient',

	SOURCE_FILES_TWSCLIENT,

	link_with: [ libsxmm_report_static, libsxmm_math_static, libsxmm_utils_static, libTwsOrder_static ],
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