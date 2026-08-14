# *******************************
# *** Autor: Reymon Dev       ***
# *** Datum: 11. Juli. 2026   ***
# *** Aktua: 29. Juli, 2026   ***
# *** Lizenz: AGPL-3-or-later ***
# *******************************

# *****************
# *** Variables ***
# *****************

ARCH=""
BUILDSYS=""
BUILDDIR=""
EXTRA_FLAGS=""

# ******************
# *** Set Config ***
# ******************

while [[ $# -gt 0 ]]; do

	case "$1" in

		--meson|--cmake-make|--cmake-ninja)
			BUILDSYS="$1"
			;;

		--x86_64|--aarch64)
			ARCH="$1"
			;;

		*)
			EXTRA_FLAGS="$EXTRA_FLAGS $1"
			;;
	esac
	shift
done

# ***********************
# *** Create Builddir ***
# ***********************

case "$BUILDSYS" in

	--meson)
		BUILDDIR="./build/meson"
		;;

	--cmake-make)
		BUILDDIR="./build/cmake/make"
		;;

	--cmake-ninja)
		BUILDDIR="./build/cmake/ninja"
		;;

	*)
		echo "Don't supported build system: $BUILDSYS"
		echo "Supported build systems:"
		echo "    --meson"
		echo "    --cmake-make"
		echo "    --cmake-ninja"
		exit 0
		;;

esac

case "$ARCH" in

	--x86_64)
		BUILDDIR="$BUILDDIR/x86_64"
		;;

	--aarch64)
		BUILDDIR="$BUILDDIR/aarch64"
		;;

	*)
		echo "Don't supported architecture: $ARCH"
		echo "Supported architectures:"
		echo "    --x86_64"
		echo "    --aarch64"
		exit 0
		;;
esac

# *************
# *** Logic ***
# *************

case "$BUILDSYS" in

	--meson)
		meson setup "$BUILDDIR" $EXTRA_FLAGS
	;;

	--cmake-make)
		cmake -S . -B "$BUILDDIR" $EXTRA_FLAGS
	;;

	--cmake-ninja)
		cmake -S . -B "$BUILDDIR" -G Ninja $EXTRA_FLAGS
	;;

esac