# *******************************
# *** Autor: Reymon Dev       ***
# *** Datum: 01. Juli. 2026   ***
# *** Aktua: 07. Juli. 2026   ***
# *** Lizenz: AGPL-3-or-later ***
# *******************************

project(
	'Swiss Exchange Market Maker',
	
	[ 'c', 'cpp' ],

	version: '0.1.0',
	meson_version: '>=1.11.0',
	license: 'AGPL-3-or-later',

	default_options: [
		'c_std=c23',
		'cpp_std=c++26',
		'warning_level=3',
		'strip=true',
	]
)

# *******************
# *** Environment ***
# *******************

MESON_SEARCH_INCLUDE = get_option('MESON_SEARCH_INCLUDE')

MESON_OUTPUT_LIBRARY    = get_option('MESON_OUTPUT_LIBRARY')
MESON_OUTPUT_EXECUTABLE = get_option('MESON_OUTPUT_EXECUTABLE')

MESON_INSTALL_BINDIR     = get_option('MESON_INSTALL_BINDIR')
MESON_INSTALL_LIBDIR     = get_option('MESON_INSTALL_LIBDIR')
MESON_INSTALL_INCLUDEDIR = get_option('MESON_INSTALL_INCLUDEDIR')

# *************************
# *** Project Variables ***
# *************************

PROJETC_TWSCLIENT_VERSION   = '0.5.0'
PROJECT_SXMM_MATH_VERSION   = '0.1.0'
PROJECT_SXMM_UTILS_VERSION  = '0.1.2'
PROJECT_SXMM_REPORT_VERSION = '0.1.1'

PROJETC_TWSCLIENT_SOVERSION   = '0.1'
PROJECT_SXMM_MATH_SOVERSION   = '0.1'
PROJECT_SXMM_UTILS_SOVERSION  = '0.1'
PROJECT_SXMM_REPORT_SOVERSION = '0.1'

PROJECT_BUILD_RPATH_SXMM_CLI = get_option('PROJECT_BUILD_RPATH_SXMM_CLI')
PROJECT_BUILD_RPATH_SXMM_GUI = get_option('PROJECT_BUILD_RPATH_SXMM_GUI')

PROJECT_INSTALL_RPATH_SXMM_CLI = get_option('PROJECT_INSTALL_RPATH_SXMM_CLI')
PROJECT_INSTALL_RPATH_SXMM_GUI = get_option('PROJECT_INSTALL_RPATH_SXMM_GUI')

PROJECT_BUILD_BY_DEFAULT_SXMM_GUI = get_option('PROJECT_BUILD_BY_DEFAULT_SXMM_GUI')

PROJECT_UNIQUE_DIR_INCLUDE = get_option('PROJECT_UNIQUE_DIR_INCLUDE')

# *******************
# *** Directories ***
# *******************

IBKR_DIR_LINKAGE_IBKR     = get_option('ibkr_dir_linkage_ibkr')
IBKR_DIR_LINKAGE_IBKR_TWS = get_option('ibkr_dir_linkage_ibkr_tws')

IBKR_DIR_INCLUDE_PROTOBUF        = get_option('ibkr_dir_include_protobuf')
IBKR_DIR_INCLUDE_TWSSOCKETCLIENT = get_option('ibkr_dir_include_TwsScoketClient')

# *************
# *** Tools ***
# *************

GDB = find_program(meson.get_external_property('gdb'))

# *************************
# *** Project Arguments ***
# *************************

add_project_arguments(
	'-Wno-switch',
	'-Wno-unused-parameter',
	'-Wno-unused-function',

	language: [ 'c', 'cpp' ]
)

add_project_link_arguments(
	'-lm',
	'-pthread',

	language: [ 'c', 'cpp' ]
)

# **************************
# *** Local Dependencies ***
# **************************

TwsSocketClient = declare_dependency(
	link_args: [
		'-L' + meson.current_source_dir() + '/' + IBKR_DIR_LINKAGE_IBKR,
		'-L' + meson.current_source_dir() + '/' + IBKR_DIR_LINKAGE_IBKR_TWS,
		'-l:libz.so',
		'-l:libbid.so',
		'-l:libprotobuf.so.23',
		'-l:libTwsSocketClient.so'
	],

	include_directories: include_directories(
		IBKR_DIR_INCLUDE_PROTOBUF,
		IBKR_DIR_INCLUDE_TWSSOCKETCLIENT
	)
)

# ***************************
# *** System Dependencies ***
# ***************************

gtk    = dependency('gtk4-wayland')
json   = dependency('yyjson')
sqlite = dependency('sqlite3')

dependencies = [
	json,
	sqlite,
	TwsSocketClient
]

# **********************************
# *** Search Include Directories ***
# **********************************

inc = include_directories(MESON_SEARCH_INCLUDE)

if PROJECT_UNIQUE_DIR_INCLUDE == true

PROJECT_DIR_INCLUDE_TWSCLIENT = include_directories(get_option('PROJECT_DIR_INCLUDE_TWSCLIENT'))

PROJECT_DIR_INCLUDE_SXMM_MATH   = include_directories(get_option('PROJECT_DIR_INCLUDE_SXMM_MATH'))
PROJECT_DIR_INCLUDE_SXMM_UTILS  = include_directories(get_option('PROJECT_DIR_INCLUDE_SXMM_UTILS'))
PROJECT_DIR_INCLUDE_SXMM_REPORT = include_directories(get_option('PROJECT_DIR_INCLUDE_SXMM_REPORT'))

else

PROJECT_DIR_INCLUDE_TWSCLIENT = []

PROJECT_DIR_INCLUDE_SXMM_MATH   = []
PROJECT_DIR_INCLUDE_SXMM_UTILS  = []
PROJECT_DIR_INCLUDE_SXMM_REPORT = []

endif

# **********************
# *** Subdirectories ***
# **********************

subdir('src/utils')
subdir('src/math')
subdir('src/report')
subdir('src/TwsOrder')
subdir('src/TwsClient')
subdir('src/kern')

# ***************************
# *** Link With Libraries ***
# ***************************

libraries = [
	libsxmm_math_static,
	libsxmm_utils_static,
	libsxmm_report_static,
	libTwsClient_static,
]

# *******************
# *** Executables ***
# *******************

BINARY_SXMM_CLI = executable(
	'sxmm',
	
	SOURCE_FILES_KERN_CLI,

	link_with: libraries,

	dependencies: dependencies,
	
	include_directories: inc,

	build_subdir: MESON_OUTPUT_EXECUTABLE,

	build_rpath:   PROJECT_BUILD_RPATH_SXMM_CLI,
	install_rpath: PROJECT_INSTALL_RPATH_SXMM_CLI,

	install: true,
	install_dir: MESON_INSTALL_BINDIR
)

BINARY_SXMM_GUI= executable(
	'sxmm_gui',
	
	SOURCE_FILES_KERN_GUI,

	c_args: '-Wno-pedantic',

	link_with: [ libsxmm_utils_static, libsxmm_math_static ],

	dependencies: [ gtk, dependencies ],
	
	include_directories: inc,

	build_subdir: MESON_OUTPUT_EXECUTABLE,

	build_rpath:   PROJECT_BUILD_RPATH_SXMM_GUI,
	install_rpath: PROJECT_INSTALL_RPATH_SXMM_GUI,

	install: true,
	install_dir: MESON_INSTALL_BINDIR,

	build_by_default: PROJECT_BUILD_BY_DEFAULT_SXMM_GUI
)

# ***********************
# *** Install Headers ***
# ***********************

install_headers(
	'include/TwsClient/Common.h',
	'include/TwsClient/Math.h',
	'include/TwsClient/Report.h',
	'include/TwsClient/Risk.h',
	'include/TwsClient/Utils.h',

	install_dir: MESON_INSTALL_INCLUDEDIR + '/TwsClient'
)

install_headers(
	'include/TwsClient.h',
	'include/TwsClient.hpp',

	install_dir: MESON_INSTALL_INCLUDEDIR
)

# *******************
# *** Run Targets ***
# *******************

run_target('run',   command: [ BINARY_SXMM_CLI ])
run_target('debug', command: [ GDB, BINARY_SXMM_CLI ])

run_target('run_gui',   command: [ BINARY_SXMM_GUI ])
run_target('debug_gui', command: [ GDB, BINARY_SXMM_GUI ])