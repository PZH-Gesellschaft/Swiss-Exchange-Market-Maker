// **********************************
// *** Author: Enosis Technology  ***
// *** Date:   April 20 from 2026 ***
// *** Update: April 20 from 2026 ***
// *** License: AGPL-3-or-later   ***
// **********************************

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <yyjson.h>
#include <TwsClient.h>

// ************************
// *** Static Functions ***
// ************************

static void update(SXMMJson_t* json) {

	if (json -> document) yyjson_doc_free(json -> document);

	json -> flg       = YYJSON_READ_ALLOW_COMMENTS | YYJSON_READ_ALLOW_TRAILING_COMMAS;
	json -> document  = yyjson_read_file(json -> file_name, json -> flg, NULL, &json -> err);
	json -> root      = yyjson_doc_get_root(json -> document);

}

static void free_s(SXMMJson_t* json) {
	
	if (json -> document) {
		yyjson_doc_free(json -> document);
		json -> document = NULL;
		return;
	}

	json -> document = NULL;
}

// ****************
// *** Function ***
// ****************

void sxmm_init_json(SXMMJson_t* json) {

	json -> update = update;
	json -> free   = free_s;

	free_s(json);
	update(json);
}