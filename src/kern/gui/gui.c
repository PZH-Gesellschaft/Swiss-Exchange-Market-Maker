// *******************************
// *** Author: Reymon Dev      ***
// *** Datum: 31. Juli. 2026   ***
// *** Aktua: 31. Juli. 2026   ***
// *** Lizenz: AGPL-3-or-later ***
// *******************************

// ******************************
// *** Standard C++ Libraries ***
// ******************************

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// *****************
// *** Libraries ***
// *****************

#include <TwsClient.h>
#include <gtk/gtk.h>
#include <sxmm.h>

// ************************
// *** Global Variables ***
// ************************

// ************************
// *** Static Variables ***
// ************************

// ************************
// *** Static Functions ***
// ************************

//####################
//#### Entry Point ###
//####################

int main(int argc, char** argv) {

	int status;
	GtkApplication* app;

	app = gtk_application_new("dev.reymon", G_APPLICATION_DEFAULT_FLAGS);
	g_signal_connect(app, "activate", G_CALLBACK(sxmm_gtk_callback), NULL);

	status = g_application_run(G_APPLICATION(app), argc, argv);
	g_object_unref(app);

	return status;
}