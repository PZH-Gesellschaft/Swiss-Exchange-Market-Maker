# *******************************
# *** Autor: Reymon Dev       ***
# *** Datum: 25. April. 2026  ***
# *** Aktua: 23. Juni. 2026   ***
# *** Lizenz: AGPL-3-or-later ***
# *******************************

# *****************
# *** Variables ***
# *****************

SOURCE_FILES_UTILS = []

# **********************
# *** Subdirectories ***
# **********************

subdir('json')
subdir('setting')
subdir('watcher')

# *****************
# *** Libraries ***
# *****************

libsxmm_utils_static = static_library(
	'sxmm_utils',

	SOURCE_FILES_UTILS,

	dependencies: dependencies,
	include_directories: inc,

	pic: true,
	build_subdir: MESON_OUTPUT_LIBRARY,
	build_by_default: true,

	install: true,
	install_dir: MESON_INSTALL_LIBDIR
)

libsxmm_utils_shared = shared_library(
	'sxmm_utils',

	SOURCE_FILES_UTILS,

	dependencies: dependencies,
	include_directories: inc,

	version:   PROJECT_SXMM_UTILS_VERSION,
	soversion: PROJECT_SXMM_UTILS_SOVERSION,
	
	build_subdir: MESON_OUTPUT_LIBRARY,

	install: true,
	install_dir: MESON_INSTALL_LIBDIR
)