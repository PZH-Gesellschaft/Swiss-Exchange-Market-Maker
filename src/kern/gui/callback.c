// *******************************
// *** Author: Reymon Dev      ***
// *** Datum: 31. Juli. 2026   ***
// *** Aktua: 31. Juli. 2026   ***
// *** Lizenz: AGPL-3-or-later ***
// *******************************

// *****************
// *** Libraries ***
// *****************

#include <sxmm.h>

// **************************
// *** External Functions ***
// **************************

extern void sxmm_gtk_button_change(void);

// ****************
// *** Function ***
// ****************

void sxmm_gtk_callback(GtkApplication* app, gpointer user_data) {

	GtkWidget* window;
	GtkWidget* button;

	window = gtk_application_window_new(app);

	gtk_window_set_title(GTK_WINDOW(window), "Swiss Exchange Market Maker");
	gtk_window_set_default_size(GTK_WINDOW(window), 640, 480);

	button = gtk_button_new_with_label("Test");
	
	gtk_widget_set_halign(button, GTK_ALIGN_CENTER);
	gtk_widget_set_valign(button, GTK_ALIGN_CENTER);
	
	g_signal_connect(button, "clicked", G_CALLBACK(sxmm_gtk_button_change), NULL);
	
	gtk_window_set_child(GTK_WINDOW(window), button);
	gtk_window_present(GTK_WINDOW(window));

}