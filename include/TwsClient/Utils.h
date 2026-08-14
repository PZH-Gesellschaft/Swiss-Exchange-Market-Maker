// *******************************
// *** Autor: Reymon Dev       ***
// *** Datum: 25. Mai. 2026    ***
// *** Aktua: 25. Mai. 2026    ***
// *** Lizenz: AGPL-3-or-later ***
// *******************************

#ifndef TWSCLIENT_TEMPLATE_UTILS_H
#define TWSCLIENT_TEMPLATE_UTILS_H

// ***************
// *** Aliases ***
// ***************

// ******************
// *** Enumerates ***
// ******************

typedef enum SXMMStateFile {

	SXMM_ST_WATCHER_SUCCESS = 0,
	SXMM_ST_WATCHER_FAILURE = 1,
	SXMM_ST_WATCHER_ERROR   = -1,

	SXMM_ST_WATCHER_BASE_CHANGE_BITS = 0b01000000,

	SXMM_ST_WATCHER_CHANGE     = 1 | SXMM_ST_WATCHER_BASE_CHANGE_BITS,
	SXMM_ST_WATCHER_NO_CHANGES = 2 | SXMM_ST_WATCHER_BASE_CHANGE_BITS

} SXMMStateFile_t;

// ******************
// *** Structures ***
// ******************

typedef struct SXMMFileWatcher {

	int fd; // File Descriptor
	int wd; // Watch Descriptor

} SXMMFileWatcher_t;

typedef struct SXMMJson {

	// File
	char* file_name;

	// Json config
	yyjson_doc* document;
	yyjson_val* root;
		
	yyjson_read_flag flg;
	yyjson_read_err  err;

	// *****************************
	// *** Pointers to Functions ***
	// *****************************

	void (*update)(struct SXMMJson*);
	void (*free)(struct SXMMJson*);

} SXMMJson_t;

typedef struct SXMMSetting {

	// Connection Settings
	char* host;
	int   port;
	int   userId;
	bool  extraAuth;

	// Json Members
	char* symbol;    // Symbol to operate
	char* secType;   // Sector Type
	char* exchange;  // The exchange on which the security is listed
	char* currency;  // Currency
	
	double bid;       // Number of orders on bid
	double ask;       // Number of orders on ask
	double quantity;  // Size of the orders
	double inventory; // Max inventory

	double gamma; // Risk Aversion

	bool exit; // For break

	// *****************************
	// *** Pointers to Functions ***
	// *****************************

	void (*update)(struct SXMMSetting*, SXMMJson_t*);
	void (*update_params)(struct SXMMSetting*, SXMMJson_t*);

} SXMMSetting_t;

// ************************
// *** Global Variables ***
// ************************

// *****************
// *** Functions ***
// *****************

extern void sxmm_init_json(SXMMJson_t*);
extern void sxmm_init_setting(SXMMSetting_t*, SXMMJson_t*);

extern SXMMStateFile_t sxmm_file_watcher_init(SXMMFileWatcher_t*, const char*);
extern SXMMStateFile_t sxmm_file_watcher_check(SXMMFileWatcher_t*);
extern void            sxmm_file_watcher_close(SXMMFileWatcher_t*);

#endif // TWSCLIENT_TEMPLATE_UTILS_H