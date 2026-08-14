# ********************************
# *** Author: Reymon Dev       ***
# *** Date:   14. April. 2026  ***
# *** Update: 25. Juli. 2026   ***
# *** License: AGPL-3-or-later ***
# ********************************

# ******************
# *** Variables ****
# ******************

SOURCE_FILES_MATH = []

# **********************
# *** Subdirectories ***
# **********************

subdir('market')
subdir('orderbook')

# *************
# *** Files ***
# *************

SOURCE_FILES_MATH_ROOT = files(
	'ask_size.c',
	'bid_size.c',
	'inventory.c',
	'kappa.c',
	'spread_max.c',
	'spread_min.c',
	'volatility.c'
)

# ******************************
# *** Control Files Addition ***
# ******************************

SOURCE_FILES_MATH += SOURCE_FILES_MATH_ROOT

# *****************
# *** Libraries ***
# *****************

libsxmm_math_static = static_library(
	'sxmm_math',

	SOURCE_FILES_MATH,

	dependencies: dependencies,
	include_directories: inc,
	
	pic: true,
	build_subdir: MESON_OUTPUT_LIBRARY,

	install: true,
	install_dir: MESON_INSTALL_LIBDIR
)

libsxmm_math_shared = shared_library(
	'sxmm_math',

	SOURCE_FILES_MATH,

	dependencies: dependencies,
	include_directories: inc,

	version:   PROJECT_SXMM_MATH_VERSION,
	soversion: PROJECT_SXMM_MATH_SOVERSION,

	build_subdir: MESON_OUTPUT_LIBRARY,

	install: true,
	install_dir: MESON_INSTALL_LIBDIR
)