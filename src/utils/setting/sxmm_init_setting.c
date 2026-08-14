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

static void update(struct SXMMSetting* setting, SXMMJson_t* json) {

	yyjson_val* root = json -> root;

	// Interactive Brokers Settings
	setting -> host      = (char*) yyjson_get_str(yyjson_obj_get(root, "host"));
	setting -> port      = (int)   yyjson_get_int(yyjson_obj_get(root, "port"));
	setting -> userId    = (int)   yyjson_get_int(yyjson_obj_get(root, "userId"));
	setting -> extraAuth = (_Bool) yyjson_get_bool(yyjson_obj_get(root, "extraAuth"));
	
	// Symbol Settings
	setting -> symbol    = (char*) yyjson_get_str(yyjson_obj_get(root, "symbol"));
	setting -> secType   = (char*) yyjson_get_str(yyjson_obj_get(root, "secType"));
	setting -> exchange  = (char*) yyjson_get_str(yyjson_obj_get(root, "exchange"));
	setting -> currency  = (char*) yyjson_get_str(yyjson_obj_get(root, "currency"));

	// Order Settings
	setting -> bid       = (double) yyjson_get_num(yyjson_obj_get(root, "bid"));
	setting -> ask       = (double) yyjson_get_num(yyjson_obj_get(root, "ask"));
	setting -> quantity  = (double) yyjson_get_num(yyjson_obj_get(root, "quantity"));
	setting -> inventory = (double) yyjson_get_num(yyjson_obj_get(root, "inventory"));

	// Risk Settings
	setting -> gamma = (double) yyjson_get_num(yyjson_obj_get(root, "gamma"));

	// Handle bot for runtime
	setting -> exit = (bool) yyjson_get_bool(yyjson_obj_get(root, "exit"));
}

static void update_params(SXMMSetting_t* setting, SXMMJson_t* json) {

	yyjson_val* root = json -> root;

	// Symbol Settings
	setting -> symbol    = (char*) yyjson_get_str(yyjson_obj_get(root, "symbol"));
	setting -> secType   = (char*) yyjson_get_str(yyjson_obj_get(root, "secType"));
	setting -> exchange  = (char*) yyjson_get_str(yyjson_obj_get(root, "exchange"));
	setting -> currency  = (char*) yyjson_get_str(yyjson_obj_get(root, "currency"));

	// Order Settings
	setting -> bid       = (double) yyjson_get_num(yyjson_obj_get(root, "bid"));
	setting -> ask       = (double) yyjson_get_num(yyjson_obj_get(root, "ask"));
	setting -> quantity  = (double) yyjson_get_num(yyjson_obj_get(root, "quantity"));
	setting -> inventory = (double) yyjson_get_num(yyjson_obj_get(root, "inventory"));

	// Risk Settings
	setting -> gamma = (double) yyjson_get_num(yyjson_obj_get(root, "gamma"));

	// Handle bot for runtime
	setting -> exit = (bool) yyjson_get_bool(yyjson_obj_get(root, "exit"));

}

// ****************
// *** Function ***
// ****************

void sxmm_init_setting(struct SXMMSetting* setting, SXMMJson_t* json) {

	setting -> update = update;
	setting -> update_params = update_params;

	setting -> update(setting, json);
}