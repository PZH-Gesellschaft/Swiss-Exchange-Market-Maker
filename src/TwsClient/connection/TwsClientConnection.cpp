// *****************************
// *** Autor: Reymon Dev     ***
// *** Datum: 26. Juli. 2026 ***
// *** Aktua: 27. Juli. 2026 ***
// *** Lizenz: MIT           ***
// *****************************

// *****************
// *** Libraries ***
// *****************

#include <cstddef>
#include <thread>
#include <chrono> 
#include <TwsClient.hpp>

// *****************
// *** Constants ***
// *****************

#define MAX_ATTEMPTS (50) // Max Number of disconnections
#define SLEEP_TIME   (10) // Sleep time for the thread

// ************************
// *** Static Variables ***
// ************************

// *****************
// *** Functions ***
// *****************

void TwsClientConnection(int argc, char* argv) {

	SXMMJson    json{};        // Structure for handling the JSON file
	SXMMSetting setting{};     // Structure for handling JSON data
	SXMMFileWatcher watcher{}; // Structure for watch changes in json

	TwsClient client;

	json.file_name = argv; // Set name of the instrument
	
	sxmm_init_json(&json); // Read json of the instrument

	if (!json.document) return; // If json don't exist, exit;

	sxmm_init_setting(&setting, &json); // Get settings of the instrument
	sxmm_file_watcher_init(&watcher, json.file_name); // Start watching

	// ***************
	// *** Operate ***
	// ***************

	while (true) {

		// Verifie if file change
		if(sxmm_file_watcher_check(&watcher) == SXMM_ST_WATCHER_CHANGE) {
			json.update(&json);
			setting.update(&setting, &json);
		}

		// Break loop if disconnection equal to 50
		if (setting.exit == true) {	
			sxmm_file_watcher_close(&watcher);
			json.free(&json); // Free Json
			break;
		}

		// Connection
		client.connect(
			setting.host,     // Host for the port
			setting.port,     // Port to use
			setting.userId,   // User id (unique for connection)
			setting.extraAuth // Extra Authentication?
		);
		
		// Main loop
		while (client.isConnected())
			client.start(&json, &setting, &watcher); // Function in which the bot’s logic begins

		// Sleep Threads if disconnect and wait for reconnection
		std::this_thread::sleep_for(
			std::chrono::seconds(SLEEP_TIME) // Sleep thread while IB Gateway or Trader Work Station log in
		);
	}

	return;
}