// *******************************
// *** Author: Reymon Dev      ***
// *** Datum: 04. April. 2026  ***
// *** Aktua: 15. Juli. 2026   ***
// *** Lizenz: AGPL-3-or-later ***
// *******************************

// ******************************
// *** Standard C++ Libraries ***
// ******************************

#include <iostream>
#include <cstdlib>
#include <vector>
#include <thread>

// *****************
// *** Libraries ***
// *****************

#include <TwsClient.hpp>

// ************************
// *** Global Variables ***
// ************************

char instruments[TwsClient_max_instruments][TwsClient_root_instrument_size];

// ************************
// *** Static Variables ***
// ************************

static size_t array_size;
static std::vector<std::thread> threads;

// ************************
// *** Static Functions ***
// ************************

// *******************
// *** Entry Point ***
// *******************

int main(void) {

	// **********************
	// *** Test Functions ***
	// **********************

	// *****************
	// *** Variables ***
	// *****************

	// Json Sample Structure
	SXMMJson_t json = {
		.file_name = (char*) "config.json",
		.document  = NULL,
		.root      = NULL,
		
		.flg       = 0,
		.err       = { 0, "Hola", 0 },

		.update = NULL,
		.free   = NULL
	};

	// ******************
	// *** Initialize ***
	// ******************

	sxmm_init_json(&json);

	if (!json.document) return EXIT_FAILURE;

	// *****************
	// *** Get Files ***
	// *****************

	yyjson_val* p_instruments = yyjson_obj_get(json.root, "instruments"); // Get Array of files to the config for the instruments

	// Verifie if the instruments array exist
	if (!p_instruments) {

		json.free(&json);
		return EXIT_FAILURE;
	
	}

	array_size = yyjson_arr_size(p_instruments); // Get size from array

	// Verifie limit of instruments supported for ibkr
	if (array_size > TwsClient_max_instruments || array_size == 0) {

		printf(
			"Instrument limit: %d\n"
			"Past instruments: %ld\n",
			TwsClient_max_instruments,
			array_size
		);

		json.free(&json);

		return EXIT_FAILURE;
	}

	// Save the configuration files for the instruments to be used
	for (size_t i = 0; i < array_size; i = i + 1) {

		yyjson_val* p_file = yyjson_arr_get(p_instruments, i); // Get file of the array

		// Save File
		snprintf(
			instruments[i],
			TwsClient_root_instrument_size,
			"%s",
			yyjson_get_str(p_file)
		);
	
	}

	// **************************
	// *** Program Main Logic ***
	// **************************

	threads.reserve(array_size);

	for (size_t i = 0; i < array_size; i = i + 1)
		threads.emplace_back(
			TwsClientConnection, // Function for managing the connection
			1,				     // Number of arguments
			instruments[i]       // Specify the file path
		);

	for (size_t i = 0; i < array_size; i = i + 1)
		threads[i].join();

	// ********************
	// *** Free Threads ***
	// ********************

	json.free(&json);

	// *******************
	// *** End Program ***
	// *******************

	return EXIT_SUCCESS;
}