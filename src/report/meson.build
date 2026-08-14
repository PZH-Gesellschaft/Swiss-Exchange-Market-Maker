# *******************************
# *** Autor: Reymon Dev       ***
# *** Datum: 03/04/2026       ***
# *** Aktua: 03/04/2026       ***
# *** Lizenz: AGPL-3-or-later ***
# *******************************

# *****************
# *** Variables ***
# *****************

SOURCE_FILES_REPORT = []

# **********************
# *** Subdirectories ***
# **********************

subdir('exceptions')

# *************
# *** Files ***
# *************

SOURCE_FILES_REPORT_ROOT = files(
	'generate.cpp'
)

# *************************************
# *** Control Source Files Addition ***
# *************************************

SOURCE_FILES_REPORT += SOURCE_FILES_REPORT_ROOT

# *****************
# *** Libraries ***
# *****************

libsxmm_report_static = static_library(
	'sxmm_report',

	SOURCE_FILES_REPORT,

	dependencies: dependencies,
	include_directories: inc,

	pic: true,
	build_subdir: MESON_OUTPUT_LIBRARY,

	install: true,
	install_dir: MESON_INSTALL_LIBDIR
)

libsxmm_report = shared_library(
	'sxmm_report',

	SOURCE_FILES_REPORT,

	dependencies: dependencies,
	include_directories: inc,

	version:   PROJECT_SXMM_REPORT_VERSION,
	soversion: PROJECT_SXMM_REPORT_SOVERSION,

	build_subdir: MESON_OUTPUT_LIBRARY,

	install: true,
	install_dir: MESON_INSTALL_LIBDIR
)